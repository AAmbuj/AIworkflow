# C++ coding guidelines (ASIL-B)

The normative rule set for AI assistants and humans is
[.github/skills/asilb-cpp-coding/SKILL.md](../../.github/skills/asilb-cpp-coding/SKILL.md). This page
explains the reasoning and the tool chain behind it.

## Language and build

- C++17, built only with the hermetic LLVM 19 toolchain and Ubuntu noble sysroot from `MODULE.bazel`.
- Production copts: `SAFETY_COPTS` in `bazel/cc/copts.bzl` (`-Wall -Wextra -Wpedantic -Werror
  -Wconversion -Wsign-conversion -Wshadow -Wold-style-cast … -fno-exceptions -fno-rtti`).
- Tests: `TEST_COPTS` (same warnings, exceptions/RTTI allowed for GoogleTest).

## Design principles

- **Deterministic execution**: fixed memory footprint (all state in members), constant run time per
  `Step` (no loops depending on input), no exceptions, no heap, no floating point.
- **Strong types** (`SpeedKph`) and `enum class` with explicit underlying type for every signal.
- **OOP**: the public API is the abstract interface `IOverspeedWarningFunction`. Units are `final`
  classes composed by value in `SpeedMonitor` (no ownership through pointers).
- **Contracts in headers**: caller obligations in `@pre` or "Behavior is undefined unless:".
  Guarantees go in CompReqs. Integrator duties go in AoUs.

## Static analysis

- clang-tidy profile: `quality/static_analysis/.clang-tidy`. It runs as a Bazel aspect, so it is
  cached per target (`bazel build --config=lint`).
- Mapping to MISRA C++:2023 / AUTOSAR C++14: `quality/static_analysis/misra_mapping.md`.
- CodeQL `cpp-security-and-quality` suite from the pinned bundle: `quality/codeql/`.

## Deviations

A deviation (NOLINT, coverage justification, disabled check) needs:

- a comment with the rule and the reason at the location,
- an entry in `quality/coverage/coverage_justifications.yaml` for coverage deviations,
- approval by the safety reviewer (CODEOWNERS covers `quality/`).
