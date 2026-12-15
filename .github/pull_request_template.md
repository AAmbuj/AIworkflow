## Summary

<!-- What changes and why. Link the work item / user story. -->

## Traceability (Agile V-Model)

- Requirements touched (ASR / FEAT / COMP / AoU IDs):
- Architecture / unit design updated: yes / no / not needed
- Failure modes / FTA / assessments updated: yes / no / not needed

## Definition of Done

- [ ] Requirements (TRLC) updated first, then design `.puml`, then code
- [ ] Every new/changed behaviour has a unit or integration test with `lobster-tracing` to a CompReq
- [ ] `test_case_coverage.lock.yaml` regenerated (`bazel run //speed_limiter:SpeedMonitoring.update`)
- [ ] Caller obligations documented as `@pre` / "Behavior is undefined unless:" in public headers
- [ ] `tools/quality/check.sh fast` passes locally (includes the `sentinel` Safety Sentinel gate); CI green (coverage 100 % line + branch on SEooC)
- [ ] No weakening of `.clang-tidy`, coverage thresholds or justifications without safety review
- [ ] Safety reviewer approval (CODEOWNERS) for safety work products

## AI assistance

- [ ] AI-assisted: yes / no. If yes, the author reviewed every AI-generated line and is accountable for it
