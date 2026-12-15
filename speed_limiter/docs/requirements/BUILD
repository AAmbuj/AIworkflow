load(
    "@score_tooling//bazel/rules/rules_score:rules_score.bzl",
    "assumed_system_requirements",
    "component_requirements",
    "feature_requirements",
)

package(default_visibility = ["//speed_limiter:__subpackages__"])

# Platform (assumed system) requirements -> feature requirements -> component requirements.
assumed_system_requirements(
    name = "assumed_system_requirements",
    srcs = ["assumed_system_requirements.trlc"],
)

feature_requirements(
    name = "feature_requirements",
    srcs = ["feature_requirements.trlc"],
    deps = [":assumed_system_requirements"],
)

component_requirements(
    name = "component_requirements",
    srcs = ["component_requirements.trlc"],
    deps = [
        ":assumed_system_requirements",
        ":feature_requirements",
    ],
)
