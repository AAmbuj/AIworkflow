---
name: safety-sentinel
description: "SEooC safety work-product review checklist (rules_score). USE FOR: reviewing or writing assumptions of use (aous.trlc), component/feature requirements, public header Doxygen contracts, failure modes, FTA (fta_*.puml), assessments, unit design .rst and BUILD wiring of a dependable_element. Use before opening or approving a PR that touches speed_limiter/docs, design, safety_analysis or public headers."
argument-hint: "SEooC folder or work product to review"
---

# Safety Sentinel checklist

Apply every section to the changed SEooC. Report each violation with file, line and the rule.

## 1. BUILD and scope

- Concrete `cc_library` targets are not public; integrators use `//speed_limiter:speed_limiter_lib`.
- Every `cc_test` in the SEooC uses `TEST_COPTS` (warnings as errors) and is linted by `--config=lint`.
- No placeholder `.cpp` files; no `detail::` helpers modelled as separate units.
- `assumptions_of_use` has no dependency on fault trees.
- `fta_element_wide_causes.puml` contains only `TechStackDefect`, `PlatformLimitationOrDefect` and
  `FloatingPointExceptionTrapped`.

## 2. Public header Doxygen contracts

- Every caller obligation is in `@pre` (checked) or `Behavior is undefined unless:` (unchecked).
  Never only in `@param`.
- Delegating overloads repeat inherited preconditions.
- UB checklist: iterator categories, range validity and capacity, no aliasing, arithmetic
  representability, moved-from state, lifetime, threading. Separate correctness conditions from UB.

## 3. Requirements and AoUs

- `CompReq` states **guarantees** with exact predicates and boundaries, never caller obligations or UB.
- Every CompReq derives from a FeatReq, and every FeatReq from an AssumedSystemReq.
- AoUs name the SEooC in double backticks (` ``speed_limiter`` `) and are concise; per-function
  constraints live in Doxygen.
- No floating-point claims unless the API uses FP (this SEooC does not).

## 4. Failure modes and FTA

- One failure mode per public API effect, each referencing the violated **CompReq**.
- `*UndefinedBehavior` failure modes list **all 5** guidewords: LossOfFunction, ArbitraryExecution,
  PartialFunction, Wrong, ExceedingFunction.
- Caller root causes are specific mechanisms (concurrent access, call after lifetime, missed cycle,
  wrong qualifier, …), not generic "misuse".
- Capacity exhaustion is `LossOfFunction`, not UB.

## 5. Assessments, unit design and tests

- Implementation-error assessments: `measures = []`; the rationale names the real test functions and
  the coverage/sanitizer gates. **Every test name cited must exist** (grep it).
- Caller/integrator assessments list only the AoUs argued in the rationale.
- `*_design.rst` contains only Complexity (Runtime, Space), Memory Allocation and Thread Safety, all quantitative.
- `test_case_coverage.lock.yaml` is regenerated and every CompReq is covered by at least one test.

## Validation

- `tools/quality/check.sh sentinel` — automated Safety Sentinel gate
  ([safety_sentinel.py](../../../tools/quality/safety_sentinel.py)). Its rule IDs `SS-<section>.<n>`
  map to the sections above. It runs locally in `check.sh fast` and in CI as job `safety_sentinel`.
  A failing rule must be fixed in the work product, never by editing the checker.
- `tools/quality/check.sh traceability` — the rules_score validators for requirements, AoUs,
  architecture, unit designs, FTA, assessments and the test-case lock.
- Items the checker cannot decide (specificity of root causes, completeness of UB lists, quality
  of rationales) remain a manual review by the safety reviewer.
