"""Lint aspects: run with `bazel build --config=lint //...`."""

load("@aspect_rules_lint//lint:clang_tidy.bzl", "lint_clang_tidy_aspect")
load("@aspect_rules_lint//lint:ruff.bzl", "lint_ruff_aspect")

clang_tidy = lint_clang_tidy_aspect(
    binary = Label("//quality/static_analysis:clang_tidy"),
    global_config = [Label("//quality/static_analysis:.clang-tidy")],
    lint_target_headers = True,
    angle_includes_are_system = True,
    rule_kinds = ["cc_binary", "cc_library", "cc_test"],
)

ruff = lint_ruff_aspect(
    binary = Label("@aspect_rules_lint//lint:ruff_bin"),
    configs = [Label("//:ruff.toml")],
)
