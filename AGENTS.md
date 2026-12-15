# AGENTS.md — context for AI coding assistants

This repository is an **ISO 26262 ASIL-B** Safety Element out of Context (SEooC) project developed
with an Agile V-Model. AI assistants are allowed to **draft** code, tests and documentation. A human
author reviews and owns every change, and a safety reviewer approves every safety work product
(see [docs/process/ai_usage_policy.md](docs/process/ai_usage_policy.md)). No AI runs in the product
at runtime.

## Commands (all tools are hermetic, provided by Bazel; never use host compilers or linters)

| Purpose | Command |
|---|---|
| Fast local gates (pre-commit) | `tools/quality/check.sh` |
| All gates (what CI runs) | `tools/quality/check.sh full` |
| Single gate | `tools/quality/check.sh <format\|lint\|build\|test\|traceability\|sentinel\|skills\|coverage\|asan\|ubsan\|codeql\|report>` |
| Auto-format | `bazel run //:format` |
| Build / test | `bazel build //...` / `bazel test //...` |
| Traceability + SEooC validators | `bazel test //speed_limiter:all` |
| Safety Sentinel (automated safety-sentinel rules) | `bazel run //tools/quality:safety_sentinel` |
| SEooC HTML report (build / serve on :8000) | `bazel build //speed_limiter:speed_limiter_doc` / `bazel run //speed_limiter:speed_limiter_doc.serve` |
| Regenerate test-case lock | `bazel run //speed_limiter:SpeedMonitoring.update` |
| Host simulation scenario | `bazel run //tools/sim:run_scenario -- tools/sim/profiles/overspeed_warning.csv` |
| Re-sync score_tooling skills | `bazel run //:sync_skills` |

## Repository map

- `speed_limiter/` — the SEooC (example: speed monitoring with overspeed warning).
  - `docs/requirements/*.trlc` — AssumedSystemReq (platform/system), FeatReq, CompReq.
  - `docs/aous.trlc` — Assumptions of Use.
  - `design/*.puml` — architecture (static, dynamic, public API).
  - `<unit>/` — one C++ unit per folder: code, `*_test.cpp`, `docs/` unit design (`.puml` + `.rst`).
  - `integration_test/` — component tests through the public interface.
  - `safety_analysis/` — failure modes, FTA (`fta_*.puml`), assessments.
  - `BUILD` — `component`, `dependability_analysis`, `dependable_element` (rules_score).
- `quality/` — gate configs (clang-tidy, format, coverage thresholds, CodeQL).
- `bazel/` — platforms, hermetic toolchain registration, shared copts.
- `tools/` — Python tooling (simulator scenarios, coverage gate, quality runner).
- `docs/process/` — V-model, safety plan, coding guidelines, AI policy. `docs/templates/` — copy-me templates.

## Workflow rules (V-model order)

1. **Requirements first**: add or change TRLC records (`ASR → FEAT → COMP`, AoUs) before the code.
2. **Design next**: update `design/*.puml` and the unit `docs/*_class_diagram.puml`. The class
   diagram is checked against the C++ code, so it must match signatures exactly.
3. **Code**: follow the `asilb-cpp-coding` skill.
4. **Tests**: every behaviour has a GoogleTest with `RecordProperty("lobster-tracing", "SpeedLimiter.COMP_…")`
   (comma-separated IDs) plus `given`/`when`/`then`. Then regenerate the test-case lock.
5. **Safety analysis**: update failure modes, FTA and assessments; follow the `safety-sentinel` skill.
6. Run `tools/quality/check.sh` before proposing the change.

## Forbidden for AI assistants

- Weakening gates: editing `.clang-tidy` check lists, `quality/coverage/thresholds.yaml`,
  `coverage_justifications.yaml`, `-Werror`/copts, or adding `NOLINT` without an explicit human request.
- Editing `.github/skills/score-*` (synced from score_tooling; use `bazel run //:sync_skills`).
- Adding host-dependent tooling (`/usr/bin/*`, `pip install` outside the Bazel lockfile, unpinned downloads).
- Claiming tests, measures or evidence in TRLC/assessments that do not exist in the repository.
- Using dynamic memory, exceptions, RTTI or floating point in `speed_limiter/` production code.

## Skills

- `.github/skills/asilb-cpp-coding/` — ASIL-B C++ coding rules (local).
- `.github/skills/safety-sentinel/` — SEooC review checklist (local); its decidable rules are
  enforced by the `sentinel` gate (`tools/quality/safety_sentinel.py`).
- `.github/skills/score-requirements|score-architecture|score-testing|score-safety-analysis/` —
  rules_score usage (synced from eclipse-score/tooling).
