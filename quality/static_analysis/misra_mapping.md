# clang-tidy / compiler ↔ MISRA C++:2023 / AUTOSAR C++14 mapping

clang-tidy and compiler warnings are **not** a qualified MISRA checker. They give early, cheap
feedback on a subset of rules. Full MISRA C++:2023 compliance needs a qualified checker
(for example Helix QAC, Parasoft C/C++test or Coverity with MISRA packs). This gap is recorded in
[docs/process/safety_plan.md](../../docs/process/safety_plan.md).

Rule numbers are indicative. Verify them against the licensed MISRA / AUTOSAR texts when the
qualified checker is introduced; the qualified checker's report replaces this table as evidence.

| Topic | MISRA C++:2023 | AUTOSAR C++14 | Enforced here by | Coverage |
|---|---|---|---|---|
| No dynamic memory after init | 21.6.1 | A18-5-1, A18-5-2 | `cppcoreguidelines-owning-memory`, `cppcoreguidelines-no-malloc`, `hicpp-no-malloc`, review | partial |
| No exceptions | 18.x (n/a when disabled) | A15-0-1 | `-fno-exceptions`, `bugprone-exception-escape` | full (compiler) |
| No RTTI / `dynamic_cast` | — | A5-2-1 | `-fno-rtti` | full (compiler) |
| No C-style / reinterpret casts | 8.2.2, 8.2.5 | A5-2-2, A5-2-4 | `-Wold-style-cast`, `cppcoreguidelines-pro-type-cstyle-cast`, `cppcoreguidelines-pro-type-reinterpret-cast` | full |
| No `const_cast` | 8.2.3 | A5-2-3 | `cppcoreguidelines-pro-type-const-cast` | full |
| Implicit narrowing / sign conversion | 7.0.5, 7.0.6 | M5-0-4, A4-7-1 | `-Wconversion -Wsign-conversion -Werror`, `bugprone-narrowing-conversions` | partial |
| Unsigned wrap-around | 0.1.x (intent) | A4-7-1 | review + boundary tests + ubsan (`-fsanitize=undefined`) | partial |
| No recursion | 8.2.10 | A7-5-2 | `misc-no-recursion` | full |
| Switch completeness, no fallthrough | 9.4.1, 9.4.2 | M6-4-3, A6-4-1 | `-Wimplicit-fallthrough`, `hicpp-multiway-paths-covered`, `bugprone-switch-missing-default-case` | partial |
| Explicit member initialization | 15.1.4 | A8-5-0 | `cppcoreguidelines-pro-type-member-init` (`readability-redundant-member-init` disabled on purpose) | partial |
| Rule of five / special members | 15.0.1 | A12-0-1 | `cppcoreguidelines-special-member-functions`, `hicpp-special-member-functions` | full |
| Virtual destructor in base class | 15.7.1 | A12-4-1 | `-Wnon-virtual-dtor`, `cppcoreguidelines-virtual-class-destructor` | full |
| No unused / dead code | 0.1.1, 0.2.x | M0-1-1, A0-1-x | `-Wunused`, `misc-unused-*`, **100 % line + branch coverage gate** | partial |
| No macros (except include guards) | 19.0.2 | A16-0-1 | `cppcoreguidelines-macro-usage` | partial |
| No global mutable state | 6.7.2 | A3-3-2 | `cppcoreguidelines-avoid-non-const-global-variables` | full |
| Null dereference | 4.1.3 (UB) | A5-3-2 | `-Wnull-dereference`, `clang-analyzer-core.*`, asan | partial |
| Shadowing | 6.4.1 | A2-10-1 | `-Wshadow`, `bugprone-*` | full |
| Undefined behaviour in general | 4.1.3 | A0-4-x | `clang-analyzer-*`, asan + ubsan test runs, CodeQL | partial |
| Floating point | 0.0 (project rule: no FP) | A0-4-2 | review (no automated check) | gap |
| Identifier naming | — | A2-10-x (project style) | `readability-identifier-naming` | full |
