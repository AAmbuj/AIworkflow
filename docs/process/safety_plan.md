# Safety plan (ASIL-B SEooC baseline)

## Scope

- **Element**: `speed_limiter` (speed monitoring and overspeed warning), developed as a Safety
  Element out of Context per ISO 26262-10 §9.
- **Integrity**: ASIL B (`dependable_element(integrity_level = "B")`).
- **Target**: host simulation (Linux x86_64) in this repository. Target ECU integration is the
  integrator's responsibility, constrained by the AoUs in `speed_limiter/docs/aous.trlc`.
- **AI**: development assistance only (see `ai_usage_policy.md`). No AI or ML in the product.

## Work products and evidence

| ISO 26262 work product | Evidence in this repository |
|---|---|
| Safety requirements (Part 6 §6) | TRLC `AssumedSystemReq`, `FeatReq`, `CompReq`; AoUs |
| Software architectural design (Part 6 §7) | `speed_limiter/design/*.puml`, validated against units |
| Unit design (Part 6 §8) | `<unit>/docs/*_class_diagram.puml` (verified against code) + `*_design.rst` |
| Safety analysis (Part 6 §7.4.10, Part 9 §8) | failure modes, FTA, root-cause assessments |
| Unit verification (Part 6 §9) | GoogleTest + 100 % statement and branch coverage, boundary tests, asan/ubsan |
| Integration verification (Part 6 §10) | `integration_test/` through the public interface |
| Traceability | lobster reports, `test_case_coverage.lock.yaml` |
| Coding guidelines (Part 6 Table 1) | `coding_guidelines.md`, `.clang-tidy`, `copts.bzl` |
| Configuration management (Part 8 §7) | git; Bazel lockfile; hermetic toolchain pinned by version and sha256 |

## Tool classification (ISO 26262-8 §11) — initial assessment

| Tool | Use | TI | TD | TCL | Action required |
|---|---|---|---|---|---|
| LLVM/Clang 19.1.7 (hermetic) | compiles production code | TI2 | TD2 (tests on target per AoU) | TCL2 | qualify, or argue via target tests + increased confidence from use |
| GoogleTest | runs unit tests | TI2 | TD2 | TCL2 | validation suite / increased confidence from use |
| LLVM source-based coverage | coverage evidence | TI2 | TD2 | TCL2 | validation against known-coverage samples |
| clang-tidy | finds defects | TI2 | TD3 | TCL1* | *not a substitute for a qualified MISRA checker |
| rules_score / TRLC / lobster | traceability evidence | TI2 | TD2 | TCL2 | validation with negative tests |
| CodeQL | finds defects | TI1 | — | TCL1 | none |
| AI coding assistants | drafts code/docs | TI1 | — | TCL1 | human review of every change (output fully verified) |

## Known gaps before a production ASIL-B release

This repository provides the work products and the automation. A real ASIL-B release also needs:

1. **Tool qualification** of the compiler, coverage tooling, GoogleTest and rules_score/lobster
   per the table above.
2. **A qualified MISRA C++:2023 checker**. clang-tidy covers only a subset
   (`quality/static_analysis/misra_mapping.md`).
3. **Target and HIL testing**: tests run on host only. AOU_ExecutionEnvironment requires
   re-running the tests on the target with the qualified toolchain.
4. **Independent confirmation measures**: confirmation review, functional safety audit and
   assessment (ISO 26262-2 §6.4.7–§6.4.9) by an independent party.
5. **Hardware/software interface and resource analysis** (timing/WCET of `Step`, stack usage) on the target.
6. **Integrator-side verification** of every AoU.

## Confirmation measures and independence

- Branch protection on `main`: all CI jobs required and ≥ 1 approving review.
- CODEOWNERS: `@safety-reviewers` must approve changes to requirements, design, safety analysis,
  quality gates, toolchain and AI rules.
