load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc:cc_test.bzl", "cc_test")
load("@score_tooling//bazel/rules/rules_score:rules_score.bzl", "unit")
load("//bazel/cc:copts.bzl", "SAFETY_COPTS", "TEST_COPTS")

cc_library(
    name = "speed_monitor",
    srcs = ["speed_monitor.cpp"],
    hdrs = [
        "overspeed_warning_function.h",
        "speed_monitor.h",
    ],
    copts = SAFETY_COPTS,
    visibility = ["//speed_limiter:__subpackages__"],
    deps = [
        "//speed_limiter/common:speed_types",
        "//speed_limiter/overspeed_detector",
        "//speed_limiter/speed_signal_validator",
        "//speed_limiter/warning_manager",
    ],
)

cc_test(
    name = "speed_monitor_test",
    size = "small",
    srcs = ["speed_monitor_test.cpp"],
    copts = TEST_COPTS,
    deps = [
        ":speed_monitor",
        "@googletest//:gtest_main",
    ],
)

unit(
    name = "SpeedMonitor",
    scope = [
        "//speed_limiter/overspeed_detector",
        "//speed_limiter/speed_signal_validator",
        "//speed_limiter/warning_manager",
        "//speed_limiter/common:speed_types",
    ],
    tests = [":speed_monitor_test"],
    unit_design = ["//speed_limiter/speed_monitor/docs:unit_design"],
    visibility = ["//speed_limiter:__subpackages__"],
    implementation = [":speed_monitor"],
)
