load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc:cc_test.bzl", "cc_test")
load("@score_tooling//bazel/rules/rules_score:rules_score.bzl", "unit")
load("//bazel/cc:copts.bzl", "SAFETY_COPTS", "TEST_COPTS")

cc_library(
    name = "overspeed_detector",
    srcs = ["overspeed_detector.cpp"],
    hdrs = ["overspeed_detector.h"],
    copts = SAFETY_COPTS,
    visibility = ["//speed_limiter:__subpackages__"],
    deps = ["//speed_limiter/common:speed_types"],
)

cc_test(
    name = "overspeed_detector_test",
    size = "small",
    srcs = ["overspeed_detector_test.cpp"],
    copts = TEST_COPTS,
    deps = [
        ":overspeed_detector",
        "@googletest//:gtest_main",
    ],
)

unit(
    name = "OverspeedDetector",
    scope = ["//speed_limiter/common:speed_types"],
    tests = [":overspeed_detector_test"],
    unit_design = ["//speed_limiter/overspeed_detector/docs:unit_design"],
    visibility = ["//speed_limiter:__subpackages__"],
    implementation = [":overspeed_detector"],
)
