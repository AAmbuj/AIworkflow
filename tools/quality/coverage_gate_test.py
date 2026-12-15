"""Tests for the coverage gate."""

import sys

import pytest

from tools.quality import coverage_gate

_LCOV = """SF:speed_limiter/a.cpp
DA:1,1
DA:2,0
BRDA:2,0,0,1
BRDA:2,0,1,-
end_of_record
SF:speed_limiter/sim/sim.cpp
DA:1,0
end_of_record
"""

_THRESHOLDS = {
    "rules": [
        {"path": "speed_limiter/sim/", "exclude": True},
        {"path": "speed_limiter/", "line": 100.0, "branch": 100.0},
    ],
    "default": {"line": 0.0, "branch": 0.0},
}


def test_uncovered_line_and_branch_fail_gate():
    failures = coverage_gate.check(coverage_gate.parse_lcov(_LCOV), _THRESHOLDS, [])
    assert len(failures) == 2
    assert "missed lines [2]" in failures[0]
    assert "2:0:1" in failures[1]


def test_justified_gaps_pass_gate_and_excluded_paths_are_ignored():
    justifications = [{"file": "speed_limiter/a.cpp", "lines": [2], "branches": ["2:0:1"]}]
    failures = coverage_gate.check(coverage_gate.parse_lcov(_LCOV), _THRESHOLDS, justifications)
    assert failures == []


def test_merges_duplicate_records_by_max_hits():
    report = coverage_gate.parse_lcov(
        "SF:x.cpp\nDA:1,0\nend_of_record\nSF:x.cpp\nDA:1,3\nend_of_record\n"
    )
    assert report["x.cpp"].lines == {1: 3}


if __name__ == "__main__":
    sys.exit(pytest.main([__file__]))
