load("@score_tooling//bazel/rules/rules_score:rules_score.bzl", "unit_design")

unit_design(
    name = "unit_design",
    static = glob([
        "*.puml",
        "*.rst",
    ]),
    visibility = ["//speed_limiter:__subpackages__"],
)
