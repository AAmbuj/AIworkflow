#!/usr/bin/env bash
# Runs CodeQL (C++ security-and-quality suite) locally with the Bazel-pinned CodeQL bundle.
# Usage: quality/codeql/run_codeql_local.sh [output.sarif]
set -euo pipefail

readonly WORKSPACE="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SARIF="${1:-${WORKSPACE}/codeql-results.sarif}"
readonly DB_DIR="${WORKSPACE}/codeql-db"
# A dedicated output base gives a fresh Bazel server that runs under the CodeQL tracer
# and forces real compilations (no cached actions) so every TU is extracted.
readonly CODEQL_OUTPUT_BASE="${HOME}/.cache/bazel-codeql/output_base"

cd "${WORKSPACE}"
bazel build @codeql_bundle_linux64//:codeql_bin
# The launcher needs the complete bundle (extractors, query packs) next to it.
CODEQL="$(bazel info output_base)/$(bazel cquery --output=files @codeql_bundle_linux64//:codeql_bin 2>/dev/null)"
readonly CODEQL

rm -rf "${DB_DIR}"
bazel --output_base="${CODEQL_OUTPUT_BASE}" shutdown >/dev/null 2>&1 || true
"${CODEQL}" database create "${DB_DIR}" \
  --language=cpp \
  --source-root="${WORKSPACE}" \
  --overwrite \
  --command="bazel --output_base=${CODEQL_OUTPUT_BASE} build --strategy=CppCompile=local --nouse_action_cache --noremote_accept_cached --disk_cache= //speed_limiter/..."
bazel --output_base="${CODEQL_OUTPUT_BASE}" shutdown >/dev/null 2>&1 || true

"${CODEQL}" database analyze "${DB_DIR}" \
  --format=sarif-latest \
  --output="${SARIF}" \
  --sarif-category=cpp \
  codeql/cpp-queries:codeql-suites/cpp-security-and-quality.qls

python3 - "${SARIF}" "${WORKSPACE}/quality/codeql/codeql-config.yml" <<'PY'
import fnmatch
import json
import sys

ignored = []
for line in open(sys.argv[2], encoding="utf-8"):
    line = line.strip()
    if line.startswith("- "):
        ignored.append(line[2:].strip())


def is_ignored(uri):
    return uri.endswith("_test.cpp") or any(
        uri == p or uri.startswith(p + "/") or fnmatch.fnmatch(uri, p) for p in ignored
    )


runs = json.load(open(sys.argv[1], encoding="utf-8"))["runs"]
results = [
    r
    for run in runs
    for r in run.get("results", [])
    if not is_ignored(r["locations"][0]["physicalLocation"]["artifactLocation"]["uri"])
]
for r in results:
    loc = r["locations"][0]["physicalLocation"]
    print(f"{loc['artifactLocation']['uri']}:{loc['region']['startLine']}: {r['ruleId']}: {r['message']['text']}")
print(f"CodeQL findings: {len(results)}")
sys.exit(1 if results else 0)
PY
