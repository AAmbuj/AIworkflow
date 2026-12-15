"""Scenario tests of speed_limiter on the host simulation, traced to feature requirements."""

from __future__ import annotations

import pathlib
import sys

import pytest
from python.runfiles import Runfiles

from tools.sim import run_scenario

_RUNFILES = Runfiles.Create()
_SIM = pathlib.Path(_RUNFILES.Rlocation("_main/speed_limiter/sim/speed_limiter_sim"))
_PROFILES = pathlib.Path(
    _RUNFILES.Rlocation("_main/tools/sim/profiles/overspeed_warning.csv")
).parent


@pytest.mark.parametrize(
    ("profile", "traces"),
    [
        ("overspeed_warning.csv", "SpeedLimiter.FEAT_001"),
        ("signal_loss_recovery.csv", "SpeedLimiter.FEAT_002 SpeedLimiter.FEAT_004"),
        ("limit_handling.csv", "SpeedLimiter.FEAT_003"),
    ],
)
def test_profile_matches_expected_outputs(profile: str, traces: str) -> None:
    path = _PROFILES / profile
    assert f"Traces: {traces}" in path.read_text(encoding="utf-8")
    cycles = run_scenario.load_profile(path)
    assert run_scenario.mismatches(cycles, run_scenario.simulate(_SIM, cycles)) == []


if __name__ == "__main__":
    sys.exit(pytest.main([__file__, "-v"]))
