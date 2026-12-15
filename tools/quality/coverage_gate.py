"""Checks an lcov report against per-path line/branch thresholds.

Usage:
  bazel run //tools/quality:coverage_gate -- \
      --lcov "$(bazel info output_path)/_coverage/_coverage_report.dat"
"""

from __future__ import annotations

import argparse
import dataclasses
import pathlib
import sys

import yaml


@dataclasses.dataclass
class FileCoverage:
    lines: dict[int, int] = dataclasses.field(default_factory=dict)
    branches: dict[str, int] = dataclasses.field(default_factory=dict)


def parse_lcov(text: str) -> dict[str, FileCoverage]:
    result: dict[str, FileCoverage] = {}
    current: FileCoverage | None = None
    for raw in text.splitlines():
        line = raw.strip()
        if line.startswith("SF:"):
            current = result.setdefault(line[3:], FileCoverage())
        elif current is None:
            continue
        elif line.startswith("DA:"):
            number, hits = line[3:].split(",")[:2]
            key = int(number)
            current.lines[key] = max(current.lines.get(key, 0), int(hits))
        elif line.startswith("BRDA:"):
            number, block, branch, taken = line[5:].split(",")
            key = f"{number}:{block}:{branch}"
            count = 0 if taken == "-" else int(taken)
            current.branches[key] = max(current.branches.get(key, 0), count)
        elif line == "end_of_record":
            current = None
    return result


def _apply_justifications(report: dict[str, FileCoverage], justifications: list[dict]) -> None:
    for entry in justifications:
        cov = report.get(entry["file"])
        if cov is None:
            continue
        for number in entry.get("lines", []):
            if number in cov.lines:
                cov.lines[number] = max(cov.lines[number], 1)
        for key in entry.get("branches", []):
            if key in cov.branches:
                cov.branches[key] = max(cov.branches[key], 1)


def _rule_for(path: str, rules: list[dict], default: dict) -> dict:
    for rule in rules:
        if path.startswith(rule["path"]):
            return rule
    return default


def _percent(hit: int, total: int) -> float:
    return 100.0 if total == 0 else 100.0 * hit / total


def check(
    report: dict[str, FileCoverage], thresholds: dict, justifications: list[dict]
) -> list[str]:
    _apply_justifications(report, justifications)
    failures: list[str] = []
    for path, cov in sorted(report.items()):
        rule = _rule_for(path, thresholds.get("rules", []), thresholds.get("default", {}))
        if rule.get("exclude", False):
            continue
        line_pct = _percent(sum(1 for h in cov.lines.values() if h > 0), len(cov.lines))
        branch_pct = _percent(sum(1 for h in cov.branches.values() if h > 0), len(cov.branches))
        print(f"{path}: line {line_pct:6.2f}%  branch {branch_pct:6.2f}%")
        if line_pct < rule.get("line", 0.0):
            missed = sorted(n for n, h in cov.lines.items() if h == 0)
            failures.append(
                f"{path}: line {line_pct:.2f}% < {rule['line']}% (missed lines {missed})"
            )
        if branch_pct < rule.get("branch", 0.0):
            missed = sorted(k for k, h in cov.branches.items() if h == 0)
            failures.append(
                f"{path}: branch {branch_pct:.2f}% < {rule['branch']}% (missed {missed})"
            )
    return failures


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--lcov", required=True, type=pathlib.Path)
    parser.add_argument("--thresholds", required=True, type=pathlib.Path)
    parser.add_argument("--justifications", type=pathlib.Path)
    args = parser.parse_args(argv)

    report = parse_lcov(args.lcov.read_text(encoding="utf-8"))
    if not report:
        print(f"ERROR: no coverage data in {args.lcov}", file=sys.stderr)
        return 1
    thresholds = yaml.safe_load(args.thresholds.read_text(encoding="utf-8"))
    justifications: list[dict] = []
    if args.justifications is not None:
        loaded = yaml.safe_load(args.justifications.read_text(encoding="utf-8")) or {}
        justifications = loaded.get("justifications") or []

    failures = check(report, thresholds, justifications)
    for failure in failures:
        print(f"FAIL: {failure}", file=sys.stderr)
    print("Coverage gate:", "FAILED" if failures else "PASSED")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
