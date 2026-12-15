load(
    "@score_tooling//bazel/rules/rules_score:rules_score.bzl",
    "architectural_design",
)

architectural_design(
    name = "speed_limiter_design",
    dynamic = ["dynamic_step_cycle.puml"],
    package = "speed_limiter_api",
    public_api = [
        "public_api.puml",
        "public_api.rst",
    ],
    static = [
        "overview_design.puml",
        "static_design.puml",
    ],
    visibility = ["//speed_limiter:__subpackages__"],
)
