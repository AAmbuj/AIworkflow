load("@rules_cc//cc:cc_library.bzl", "cc_library")
load(
    "@score_tooling//bazel/rules/rules_score:rules_score.bzl",
    "component",
    "dependability_analysis",
    "dependable_element",
)

# Public entry point of the speed_limiter SEooC (SpeedLimiter.AOU_PublicApiOnly).
cc_library(
    name = "speed_limiter_lib",
    visibility = ["//visibility:public"],
    deps = ["//speed_limiter/speed_monitor"],
)

component(
    name = "SpeedMonitoring",
    components = [
        "//speed_limiter/overspeed_detector:OverspeedDetector",
        "//speed_limiter/speed_monitor:SpeedMonitor",
        "//speed_limiter/speed_signal_validator:SpeedSignalValidator",
        "//speed_limiter/warning_manager:WarningManager",
    ],
    requirements = [
        "//speed_limiter/docs/requirements:component_requirements",
        "//speed_limiter/docs/requirements:feature_requirements",
    ],
    test_case_coverage_lock = "test_case_coverage.lock.yaml",
    tests = ["//speed_limiter/integration_test:speed_monitoring_integration_test"],
)

dependability_analysis(
    name = "speed_limiter_dependability_analysis",
    arch_design = "//speed_limiter/design:speed_limiter_design",
    safety_analysis = ["//speed_limiter/safety_analysis:speed_limiter_safety_analysis"],
)

dependable_element(
    name = "speed_limiter",
    architectural_design = ["//speed_limiter/design:speed_limiter_design"],
    components = [":SpeedMonitoring"],
    dependability_analysis = [":speed_limiter_dependability_analysis"],
    glossary = ["//speed_limiter/docs:glossary"],
    integrity_level = "B",
    requirements = ["//speed_limiter/docs/requirements:feature_requirements"],
    tests = [],
)
