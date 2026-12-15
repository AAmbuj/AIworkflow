load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc:cc_test.bzl", "cc_test")
load("@score_tooling//bazel/rules/rules_score:rules_score.bzl", "unit")
load("//bazel/cc:copts.bzl", "SAFETY_COPTS", "TEST_COPTS")

cc_library(
    name = "speed_signal_validator",
    srcs = ["speed_signal_validator.cpp"],
    hdrs = ["speed_signal_validator.h"],
    copts = SAFETY_COPTS,
    visibility = ["//speed_limiter:__subpackages__"],
    deps = ["//speed_limiter/common:speed_types"],
)

cc_test(
    name = "speed_signal_validator_test",
    size = "small",
    srcs = ["speed_signal_validator_test.cpp"],
    copts = TEST_COPTS,
    deps = [
        ":speed_signal_validator",
        "@googletest//:gtest_main",
    ],
)

unit(
    name = "SpeedSignalValidator",
    scope = ["//speed_limiter/common:speed_types"],
    tests = [":speed_signal_validator_test"],
    unit_design = ["//speed_limiter/speed_signal_validator/docs:unit_design"],
    visibility = ["//speed_limiter:__subpackages__"],
    implementation = [":speed_signal_validator"],
)
