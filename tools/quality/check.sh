#!/usr/bin/env bash
# Local quality gates. Same commands as CI (.github/workflows/ci.yml).
#
# Usage: tools/quality/check.sh [fast|full|<gate>...]
#   fast (default): format lint build test traceability sentinel skills
#   full          : fast + coverage asan ubsan codeql report
#   gates         : format lint build test traceability sentinel skills coverage asan ubsan codeql report
set -euo pipefail

readonly WORKSPACE="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly TARGETS=(//speed_limiter/... //tools/...)
cd "${WORKSPACE}"

run_gate() {
  local gate="$1"
  echo "=== [${gate}] ==="
  case "${gate}" in
    format) bazel run //:format.check ;;
    lint) bazel build --config=lint "${TARGETS[@]}" ;;
    build) bazel build "${TARGETS[@]}" ;;
    test) bazel test "${TARGETS[@]}" ;;
    # rules_score checks: requirement/AoU/architecture/design/FTA consistency and test-case lock.
    traceability) bazel test //speed_limiter:all //speed_limiter/docs/... //speed_limiter/design/... //speed_limiter/safety_analysis/... ;;
    # Safety Sentinel: automated rules of .github/skills/safety-sentinel/SKILL.md on the source tree.
    sentinel) bazel run //tools/quality:safety_sentinel ;;
    coverage)
      bazel coverage --config=cov //speed_limiter/...
      bazel run //tools/quality:coverage_gate -- --lcov "$(bazel info output_path)/_coverage/_coverage_report.dat"
      ;;
    asan) bazel test --config=asan "${TARGETS[@]}" ;;
    ubsan) bazel test --config=ubsan "${TARGETS[@]}" ;;
    codeql) quality/codeql/run_codeql_local.sh ;;
    # SEooC HTML report (requirements, architecture, units, safety analysis, lobster traceability).
    report)
      bazel build //speed_limiter:speed_limiter_doc
      echo "Report: ${WORKSPACE}/bazel-bin/speed_limiter/speed_limiter_doc/html/index.html"
      ;;
    # Synced score_tooling skills must match the pinned score_tooling version.
    skills) bazel test //:sync_skills.check ;;
    *)
      echo "Unknown gate: ${gate}" >&2
      exit 2
      ;;
  esac
}

gates=()
case "${1:-fast}" in
  fast) gates=(format lint build test traceability sentinel skills) ;;
  full) gates=(format lint build test traceability sentinel skills coverage asan ubsan codeql report) ;;
  *) gates=("$@") ;;
esac

failed=()
for gate in "${gates[@]}"; do
  if ! run_gate "${gate}"; then
    failed+=("${gate}")
  fi
done

if ((${#failed[@]} > 0)); then
  echo "FAILED gates: ${failed[*]}" >&2
  exit 1
fi
echo "All gates passed: ${gates[*]}"
