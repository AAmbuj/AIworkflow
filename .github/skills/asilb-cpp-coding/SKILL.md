---
name: asilb-cpp-coding
description: "ASIL-B C++ coding rules for this repository (MISRA C++:2023 / AUTOSAR C++14 subset). USE FOR: writing or reviewing C++ in speed_limiter/ (production units, public headers, unit tests), choosing types, error handling, memory strategy, Doxygen contracts, and which copts / clang-tidy checks apply. Use whenever C++ code in a safety-relevant package is created or changed."
argument-hint: "file or unit to write/review"
---

# ASIL-B C++ coding skill

Human-readable source: [docs/process/coding_guidelines.md](../../../docs/process/coding_guidelines.md).
Rule-to-tool mapping: [quality/static_analysis/misra_mapping.md](../../../quality/static_analysis/misra_mapping.md).

## Hard rules for production code (`speed_limiter/**`, except `*_test.cpp`, `sim/`)

| # | Rule | Enforced by |
|---|---|---|
| 1 | No dynamic memory: no `new`/`delete`, `malloc`, `std::vector`/`std::string`/`std::function`, no growing containers. Use members and `std::array`. | review + `cppcoreguidelines-owning-memory`, `cppcoreguidelines-no-malloc`, `hicpp-no-malloc` |
| 2 | No exceptions, no RTTI (`-fno-exceptions -fno-rtti` via `SAFETY_COPTS`). All functions `noexcept`. | compiler + `bugprone-exception-escape` |
| 3 | No floating point. Use fixed-width integers and strong types (`SpeedKph`). | review (qualified checker gap) |
| 4 | Fixed-width integer types only (`std::uint16_t`, …). No implicit narrowing or sign conversion; widen before arithmetic that may overflow. | `-Wconversion -Wsign-conversion -Werror`, `bugprone-narrowing-conversions` |
| 5 | No recursion; every loop has a static bound. | review, `misc-no-recursion` |
| 6 | Every `switch` over an `enum class` covers all enumerators, with no `default` hiding new values. | `-Wswitch`, `hicpp-multiway-paths-covered` |
| 7 | Classes are `final` unless they are interfaces. Interfaces have a virtual dtor and protected special members. | `cppcoreguidelines-special-member-functions`, `-Wnon-virtual-dtor` |
| 8 | `[[nodiscard]]` on every function whose result carries information. | review (`modernize-use-nodiscard` is disabled because it is too broad) |
| 9 | Members are explicitly value-initialized (`std::uint8_t count_{0U};`). | `cppcoreguidelines-pro-type-member-init` |
| 10 | No `reinterpret_cast`, C-style casts, `const_cast`, unions, `goto`, variadic functions or macros other than include guards. | `cppcoreguidelines-pro-type-*`, `-Wold-style-cast`, `cppcoreguidelines-macro-usage` |
| 11 | No unreachable or dead code. Defensive branches that cannot be covered need a justification in `quality/coverage/coverage_justifications.yaml` reviewed by safety. | 100 % line + branch coverage gate |
| 12 | No global mutable state; no `static` locals with mutable state. | `cppcoreguidelines-avoid-non-const-global-variables` |

## Public API contract documentation

- Every caller obligation goes into Doxygen in the **public header**. Use `@pre` when the code checks it, and a
  `Behavior is undefined unless:` bullet list when it does not. Never hide obligations in `@param` prose.
- Every such obligation is mirrored by an AoU in `speed_limiter/docs/aous.trlc` when it is an integrator duty.
- CompReqs state guarantees only, never caller obligations or undefined behaviour.

## BUILD conventions

- Production `cc_library`: `copts = SAFETY_COPTS`, `visibility = ["//speed_limiter:__subpackages__"]`.
  Only `//speed_limiter:speed_limiter_lib` is public.
- Tests: `cc_test(size = "small", copts = TEST_COPTS)` + the `unit(...)` rule with `unit_design`.
- No placeholder `.cpp` files for header-only code.

## Tests

- GoogleTest name pattern: `Given<Context>_When<Action>_Expect<Result>`.
- Each test records `lobster-tracing` (comma-separated CompReq IDs), `given`, `when` and `then`.
- Cover boundaries (value at, below and above each threshold) and every branch.
- After changing tests, run `bazel run //speed_limiter:SpeedMonitoring.update`.

## Validation

`tools/quality/check.sh` (format, clang-tidy, build, tests, traceability), then
`tools/quality/check.sh coverage asan ubsan`.
