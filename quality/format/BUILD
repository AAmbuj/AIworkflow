load("@aspect_rules_lint//format:defs.bzl", "format_multirun")

# `bazel run //:format` fixes, `bazel run //:format.check` verifies (used by CI).
format_multirun(
    name = "format",
    cc = "@llvm_toolchain_llvm//:bin/clang-format",
    python = "@aspect_rules_lint//format:ruff",
    starlark = "@buildifier_prebuilt//:buildifier",
    visibility = ["//visibility:public"],
)
