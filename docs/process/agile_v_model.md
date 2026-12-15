# Agile V-Model

Each sprint delivers one or more **feature slices**. Every slice walks the complete V: specification
on the left, implementation at the bottom, and verification on the right. Each level is verified
against its counterpart on the left. CI enforces the right-hand side automatically on every PR.

```
 Assumed system / platform reqs (ASR) + AoU ──────────────────────── Integrator / vehicle test (out of scope, AoU)
    Feature reqs (FEAT) ──────────────────────────────────────── Scenario tests (tools/sim, pytest)
       Architecture (design/*.puml) + Component reqs (COMP) ── Component integration tests (integration_test/)
          Unit design (<unit>/docs/*.puml, *_design.rst) ─── Unit tests (GoogleTest) + coverage gate
                          Implementation (C++) ── clang-tidy, format, CodeQL, sanitizers
```

| V level | Work product | Location | Automated check |
|---|---|---|---|
| System / platform | `AssumedSystemReq`, `AoU` | `speed_limiter/docs/requirements/assumed_system_requirements.trlc`, `speed_limiter/docs/aous.trlc` | TRLC + lobster (`bazel test //speed_limiter/docs/...`) |
| Feature | `FeatReq` (`derived_from` ASR) | `speed_limiter/docs/requirements/feature_requirements.trlc` | TRLC link check; scenario tests `//tools/sim:test_scenarios` |
| Component / architecture | `CompReq` (`derived_from` FEAT), static/dynamic/public API diagrams | `speed_limiter/docs/requirements/component_requirements.trlc`, `speed_limiter/design/` | `//speed_limiter/design:speed_limiter_design`, `//speed_limiter:SpeedMonitoring` |
| Unit design | class diagram + lean design rst | `speed_limiter/<unit>/docs/` | design-vs-code verifier in `unit(...)` tests |
| Implementation | C++17 | `speed_limiter/<unit>/` | format, clang-tidy, `-Werror`, CodeQL |
| Unit verification | GoogleTest with `lobster-tracing` → CompReq | `speed_limiter/<unit>/*_test.cpp` | tests + 100 % line/branch coverage + asan/ubsan |
| Component verification | integration tests through `IOverspeedWarningFunction` | `speed_limiter/integration_test/` | `test_case_coverage.lock.yaml` |
| Safety analysis | failure modes, FTA, assessments | `speed_limiter/safety_analysis/` | `//speed_limiter/safety_analysis:speed_limiter_safety_analysis` |
| Release | dependable element | `//speed_limiter:speed_limiter` | `bazel test //speed_limiter:all` |

## Sprint flow

1. **Refinement**: the product owner and the safety manager write or adjust ASR/FEAT records and AoUs.
   The ASIL is assigned in the record (`safety = ScoreReq.Asil.B`).
2. **Definition of Ready**: FEAT approved, ASIL assigned, impacted AoUs identified, acceptance
   scenario sketched (CSV profile in `tools/sim/profiles/`).
3. **Implementation** in V order: CompReq → design `.puml` → code → tests → lock → safety analysis.
4. **Definition of Done** = the checklist in `.github/pull_request_template.md`. All CI jobs are green,
   and the CODEOWNERS safety reviewer has approved.
5. **Sprint review**: demo through the host simulator; the traceability artefacts from CI are attached.
6. **Increment baseline**: tag the `main` commit. The tag identifies requirements, design, code, tests and evidence together.

## Roles

| Role | Responsibility |
|---|---|
| Developer (human, optionally AI-assisted) | Implements the slice; owns every line incl. AI drafts |
| Reviewer | Code review, independence I0/I1 per ISO 26262-2 Table 1 for ASIL-B work products |
| Safety manager | Owns safety plan, approves `docs/`, `design/`, `safety_analysis/`, `quality/` changes |
| Product owner | Owns FEAT priority; accepts sprint demo |

## Change impact

Changing a requirement bumps its `version` and makes every `derived_from = [X@old]` link fail the
validators. This forces the derived requirements, tests and the test-case lock to be revisited. That
is the bidirectional traceability mechanism.
