"""Runs a speed profile through the speed_limiter host simulation and compares the outputs."""

from __future__ import annotations

import argparse
import dataclasses
import os
import pathlib
import subprocess
import sys


@dataclasses.dataclass(frozen=True)
class Cycle:
    speed_kph: int
    valid: bool
    limit_kph: int | None
    expected: str


def load_profile(path: pathlib.Path) -> list[Cycle]:
    cycles = []
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        speed, qualifier, limit, expected = (field.strip() for field in line.split(","))
        cycles.append(
            Cycle(
                speed_kph=int(speed),
                valid=qualifier == "valid",
                limit_kph=int(limit) if limit else None,
                expected=expected,
            )
        )
    return cycles


def simulate(sim_binary: pathlib.Path, cycles: list[Cycle]) -> list[str]:
    stdin = "".join(
        f"{c.speed_kph},{int(c.valid)},{-1 if c.limit_kph is None else c.limit_kph}\n"
        for c in cycles
    )
    result = subprocess.run(
        [str(sim_binary)], input=stdin, capture_output=True, text=True, check=True
    )
    return result.stdout.split()


def mismatches(cycles: list[Cycle], outputs: list[str]) -> list[str]:
    if len(outputs) != len(cycles):
        return [f"expected {len(cycles)} outputs, got {len(outputs)}"]
    return [
        f"cycle {index}: expected {cycle.expected}, got {output}"
        for index, (cycle, output) in enumerate(zip(cycles, outputs, strict=True))
        if cycle.expected != output
    ]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sim", type=pathlib.Path, required=True)
    parser.add_argument("profile", type=pathlib.Path)
    args = parser.parse_args()
    # `bazel run` executes in the runfiles tree; resolve user paths against the caller's cwd.
    profile = pathlib.Path(os.environ.get("BUILD_WORKING_DIRECTORY", ".")) / args.profile
    cycles = load_profile(profile)
    errors = mismatches(cycles, simulate(args.sim, cycles))
    for error in errors:
        print(error, file=sys.stderr)
    print(f"{profile.name}: {len(cycles)} cycles, {'FAILED' if errors else 'PASSED'}")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
