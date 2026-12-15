load(
    "@score_tooling//bazel/rules/rules_score:rules_score.bzl",
    "failure_modes",
    "safety_analysis",
)

failure_modes(
    name = "failure_modes",
    srcs = ["speed_limiter_failure_modes.trlc"],
    deps = ["//speed_limiter/design:speed_limiter_design"],
)

safety_analysis(
    name = "speed_limiter_safety_analysis",
    srcs = glob(["fta_*.puml"]),
    assessments = ["speed_limiter_assessments.trlc"],
    failure_modes = [":failure_modes"],
    fta_package = "speed_limiter_fta",
    safety_measures = ["//speed_limiter/docs:aous"],
    visibility = ["//speed_limiter:__subpackages__"],
)
