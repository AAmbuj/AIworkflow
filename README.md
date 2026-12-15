# AIWorkflow — ASIL-B SEooC reference project (Bazel, C++, Python, AI-assisted)

A small but complete example of how to develop **ISO 26262 ASIL-B** automotive software with an
**Agile V-Model**, **bidirectional traceability**, a **100 % hermetic Bazel build**, and
**AI coding assistants** that run inside the same safety gates as humans.

The example SEooC is `speed_limiter`: a 10 ms cyclic **speed monitor with overspeed warning**,
written in C++17 OOP with no heap, exceptions, RTTI or floating point. It builds on
[eclipse-score/tooling](https://github.com/eclipse-score/tooling) (`rules_score`, TRLC, lobster, synced AI skills).

## Quick start

```bash
tools/quality/check.sh              # fast gates: format, clang-tidy, build, tests, traceability, Safety Sentinel, skills
tools/quality/check.sh full         # + coverage gate (100 % line/branch), asan, ubsan, CodeQL, SEooC HTML report
bazel run //speed_limiter:speed_limiter_doc.serve   # SEooC HTML report on http://localhost:8000
bazel run //:format                 # auto-format C++, Python, Starlark
bazel run //tools/sim:run_scenario -- tools/sim/profiles/overspeed_warning.csv
```

Only Bazel (via bazelisk, `.bazelversion` = 8.8.2) and git are needed on the host. Everything else
is downloaded, pinned and sha-checked by Bazel. This covers the compiler, sysroot, Python, linters,
formatters, CodeQL and JDK.

## Directory tree

```
AIWorkflow/
├── MODULE.bazel / MODULE.bazel.lock  # every dependency pinned (version + sha256) → hermetic
├── .bazelrc / .bazelversion          # hermeticity flags; configs: ci, lint, cov, asan, ubsan
├── BUILD                             # //:format, //:format.check, //:sync_skills(.check)
├── AGENTS.md                         # AI entry point: commands, map, workflow, forbidden actions
├── .pre-commit-config.yaml           # hooks call the Bazel gates (no host tool versions)
├── .github/
│   ├── copilot-instructions.md       # pointer to AGENTS.md + skills
│   ├── skills/
│   │   ├── score-*/                  # synced from score_tooling (bazel run //:sync_skills), do not edit
│   │   ├── asilb-cpp-coding/         # local: ASIL-B C++ rules + enforcing tool per rule
│   │   └── safety-sentinel/          # local: SEooC safety checklist (automated part = `sentinel` gate)
│   ├── workflows/ci.yml              # PR gates (parallel jobs, cached)
│   ├── workflows/codeql.yml          # CodeQL (pinned bundle) → code scanning
│   ├── workflows/nightly.yml         # cold-cache full run + lockfile drift check
│   ├── actions/setup_bazel/          # repository + disk cache, --config=ci
│   ├── CODEOWNERS                    # safety reviewer required for safety work products
│   └── pull_request_template.md      # V-model Definition of Done
├── bazel/
│   ├── platforms/                    # //bazel/platforms:linux_x86_64
│   ├── toolchains/                   # hermetic libclang toolchain (for design-vs-code checks)
│   └── cc/copts.bzl                  # SAFETY_COPTS / TEST_COPTS
├── third_party/sysroot/              # Ubuntu noble sysroot manifest (no host /usr/include)
├── quality/                          # all gate configuration, no product code
│   ├── static_analysis/              # .clang-tidy, linters.bzl (aspects), misra_mapping.md
│   ├── format/                       # format_multirun: clang-format, ruff, buildifier
│   ├── coverage/                     # coverage.bazelrc, thresholds.yaml, coverage_justifications.yaml
│   └── codeql/                       # codeql-config.yml, run_codeql_local.sh
├── speed_limiter/                    # the SEooC (one folder per safety element)
│   ├── BUILD                         # speed_limiter_lib (public), component, dependable_element
│   ├── docs/requirements/            # ASR (platform/system), FEAT, COMP requirements (TRLC)
│   ├── docs/aous.trlc                # assumptions of use
│   ├── design/                       # architecture: static, dynamic, public API (PlantUML)
│   ├── common/                       # strong types (SpeedKph, enums)
│   ├── speed_signal_validator/       # unit: code + test + docs/ (class diagram, design rst)
│   ├── overspeed_detector/           # unit
│   ├── warning_manager/              # unit
│   ├── speed_monitor/                # unit: composes the 3 units, implements the public API
│   ├── integration_test/             # component tests through IOverspeedWarningFunction
│   ├── safety_analysis/              # failure modes, FTA per failure mode, assessments
│   ├── sim/                          # host simulator binary (QM, not part of the SEooC)
│   └── test_case_coverage.lock.yaml  # reviewed snapshot of test ↔ requirement links
├── tools/
│   ├── python/                       # hash-locked pip requirements (hermetic Python 3.11)
│   ├── sim/                          # scenario runner + CSV drive profiles (FEAT-level tests)
│   └── quality/                      # check.sh (local = CI), coverage_gate.py, safety_sentinel.py
└── docs/
    ├── process/                      # agile_v_model, safety_plan (+ gaps), coding_guidelines, ai_usage_policy
    └── templates/                    # copy-me templates: requirements, AoU, FM, FTA, assessment, unit design, test
```

To scale, add one folder per SEooC next to `speed_limiter/` with the same layout. `quality/`, `bazel/`,
`tools/` and the CI workflows are shared. CI targets `//...` patterns, so new elements are picked up automatically.

## Traceability example (one requirement, end to end)

| V level | Artifact | ID / location |
|---|---|---|
| Assumption of Use | Integrator calls `Step` every 10 ms from one thread | `SpeedLimiter.AOU_CyclicInvocation` — [aous.trlc](speed_limiter/docs/aous.trlc) |
| Platform / system req | "The system shall warn the driver when the vehicle speed exceeds the driver-selected speed limit." (ASIL B) | `SpeedLimiter.ASR_001` — [assumed_system_requirements.trlc](speed_limiter/docs/requirements/assumed_system_requirements.trlc) |
| Feature req | Warning when speed > limit + 3 km/h for 3 cycles, cleared at ≤ limit + 1 km/h | `SpeedLimiter.FEAT_001` (`derived_from` ASR_001@1) — [feature_requirements.trlc](speed_limiter/docs/requirements/feature_requirements.trlc) |
| Component req | `OverspeedDetector::Evaluate` returns `kOverspeed` on the 3rd consecutive call with speed > limit + 3 | `SpeedLimiter.COMP_OverspeedDetector_001` (`derived_from` FEAT_001@1) — [component_requirements.trlc](speed_limiter/docs/requirements/component_requirements.trlc) |
| Architecture | `SpeedMonitor` → `IOverspeedDetection` → `OverspeedDetector` | [static_design.puml](speed_limiter/design/static_design.puml), [dynamic_step_cycle.puml](speed_limiter/design/dynamic_step_cycle.puml) |
| Unit design | class diagram verified against the C++ code | [overspeed_detector_class_diagram.puml](speed_limiter/overspeed_detector/docs/overspeed_detector_class_diagram.puml) |
| C++ code | `OverspeedDetector::Evaluate` | [overspeed_detector.cpp](speed_limiter/overspeed_detector/overspeed_detector.cpp) |
| Unit test | `GivenSpeedAboveActivation_WhenHeldForDebounceCycles_ExpectOverspeed` (`lobster-tracing` = COMP_OverspeedDetector_001) | [overspeed_detector_test.cpp](speed_limiter/overspeed_detector/overspeed_detector_test.cpp) |
| Integration test | `GivenActiveLimit_WhenSpeedAboveActivationForDebounceCycles_ExpectOverspeedWarning` | [speed_monitoring_integration_test.cpp](speed_limiter/integration_test/speed_monitoring_integration_test.cpp) |
| Feature scenario | host simulation profile (`# Traces: SpeedLimiter.FEAT_001`) | [overspeed_warning.csv](tools/sim/profiles/overspeed_warning.csv) |
| Failure mode | `Step` misses the overspeed warning | `SpeedLimiterFm.StepMissingOverspeedWarning` — [speed_limiter_failure_modes.trlc](speed_limiter/safety_analysis/speed_limiter_failure_modes.trlc) |
| FTA | root causes `OverspeedDetectorLogicError`, `StepNotCalledCyclically`, … | [fta_step_missing_overspeed_warning.puml](speed_limiter/safety_analysis/fta_step_missing_overspeed_warning.puml) |
| Assessment | `OverspeedDetectorImplementationErrorAssessment` (tests + 100 % coverage), `CyclicInvocationAssessment` (AOU_CyclicInvocation) | [speed_limiter_assessments.trlc](speed_limiter/safety_analysis/speed_limiter_assessments.trlc) |

**How the links are checked.** The checks run in `bazel test //speed_limiter:all`, i.e. `check.sh traceability`:

- **Requirements:** TRLC checks that every `derived_from` link exists and points at the current version.
- **Tests:** lobster links each test to its CompReq through `lobster-tracing`. `test_case_coverage.lock.yaml` fails the build if any test or CompReq link changes without review.
- **Design:** rules_score checks the unit class diagrams against the code and the architecture against the units.
- **Safety analysis:** it checks that every public API method has a failure mode, every failure mode has root causes, every root cause has exactly one assessment, and every AoU is used as a measure.

## Hermetic build

| Concern | How it is hermetic |
|---|---|
| C++ compiler | `toolchains_llvm` LLVM/Clang 19.1.7 (+ clang-tidy, clang-format, llvm-cov from the same release); `BAZEL_DO_NOT_DETECT_CPP_TOOLCHAIN=1` disables host autodetection |
| libc / headers | Ubuntu noble **sysroot** built from a pinned apt manifest (`rules_distroless` + `score_tooling` `sysroot_from_lock`); no `/usr/include` |
| Python | `rules_python` CPython 3.11 + hash-locked `requirements_lock.txt` |
| Java (PlantUML) | `remotejdk_17` |
| Linters / formatters | `aspect_rules_lint` (ruff), `buildifier_prebuilt`, LLVM binaries |
| CodeQL | CLI bundle pinned by version + sha256 in `MODULE.bazel` (no online pack downloads) |
| Environment | `--incompatible_strict_action_env`, sandboxing without network, explicit `--platforms` |
| Dependency drift | `MODULE.bazel.lock` + `--lockfile_mode=error` in CI; nightly lockfile check |

## Quality gates (local = CI)

| Gate | `check.sh` gate | Tool | CI job |
|---|---|---|---|
| Format | `format` | clang-format, ruff format, buildifier | `format` |
| Static analysis | `lint` | clang-tidy (safety profile) + ruff, as cached Bazel aspects | `lint` |
| Build + tests | `build test` | hermetic clang, GoogleTest, pytest | `build_test` |
| Traceability / safety | `traceability` | rules_score validators (TRLC, lobster, PlantUML, FTA) | `traceability` |
| Safety Sentinel | `sentinel` | `safety_sentinel.py`: automated rules of the safety-sentinel skill (see below) | `safety_sentinel` |
| Skills drift | `skills` | `//:sync_skills.check` | `skills_sync` |
| Coverage | `coverage` | `bazel coverage --config=cov` + `coverage_gate.py` (100 % line + branch on SEooC) | `coverage` |
| Sanitizers | `asan` / `ubsan` | `-fsanitize=address` / `undefined` | `sanitizers` (matrix) |
| Security | `codeql` | CodeQL `cpp-security-and-quality` | `codeql.yml` |
| SEooC report | `report` | `dependable_element` Sphinx HTML: requirements, AoUs, architecture, units, safety analysis, lobster traceability | `traceability` (artifact `speed_limiter-seooc-report`) |

CI caches Bazel's repository cache (keyed on `MODULE.bazel.lock`) and disk cache (keyed on build
files). Jobs run in parallel, and clang-tidy results are cached per target, so a PR only re-analyses
what changed.

**Safety Sentinel gate.** [safety_sentinel.py](tools/quality/safety_sentinel.py) enforces the
mechanically decidable rules of the [safety-sentinel skill](.github/skills/safety-sentinel/SKILL.md)
and reports `file:line: [SS-x.y] message`:

| Rule | Check |
|---|---|
| SS-1.1 / 1.2 / 1.3 / 1.4 | Only `speed_limiter_lib` is public; every `cc_test` uses `TEST_COPTS`; no placeholder `.cpp`; `assumptions_of_use` has no deps |
| SS-1.5 | `fta_element_wide_causes.puml` has exactly `TechStackDefect`, `PlatformLimitationOrDefect`, `FloatingPointExceptionTrapped` |
| SS-2.1 / 2.2 | Runtime precondition checks have a matching `@pre`; no caller obligations inside `@param` |
| SS-3.1 / 3.2 / 3.3 | CompReqs state no caller obligations or UB; CompReq → FeatReq → ASR links present; AoUs name ` ``speed_limiter`` ` |
| SS-4.1 / 4.2 | `*UndefinedBehavior` failure modes have all 5 guidewords; descriptions reference existing CompReqs, not ASRs |
| SS-5.1 / 5.2 | Every test cited in an assessment exists; implementation-error assessments use `measures = []`; integrator assessments list only AoUs argued in the rationale |
| SS-5.3 / 5.4 | Unit designs contain only Complexity (Runtime, Space), Memory Allocation and Thread Safety; every CompReq is traced by a test and every trace target exists |

Judgement items, such as whether a root cause is specific enough, stay with the safety reviewer
(CODEOWNERS).

## Safety status

This is a **baseline**, not a certified product. [docs/process/safety_plan.md](docs/process/safety_plan.md)
lists what a production ASIL-B release still needs:

- tool qualification
- a qualified MISRA C++:2023 checker
- target/HIL testing and WCET/stack analysis
- independent confirmation measures

## First-time setup

```bash
git init && git add -A          # format_multirun uses git ls-files
pip install pre-commit && pre-commit install --hook-type pre-commit --hook-type pre-push   # optional
```
