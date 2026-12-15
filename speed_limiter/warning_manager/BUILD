load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc:cc_test.bzl", "cc_test")
load("@score_tooling//bazel/rules/rules_score:rules_score.bzl", "unit")
load("//bazel/cc:copts.bzl", "SAFETY_COPTS", "TEST_COPTS")

cc_library(
    name = "warning_manager",
    srcs = ["warning_manager.cpp"],
    hdrs = ["warning_manager.h"],
    copts = SAFETY_COPTS,
    visibility = ["//speed_limiter:__subpackages__"],
    deps = ["//speed_limiter/common:speed_types"],
)

cc_test(
    name = "warning_manager_test",
    size = "small",
    srcs = ["warning_manager_test.cpp"],
    copts = TEST_COPTS,
    deps = [
        ":warning_manager",
        "@googletest//:gtest_main",
    ],
)

unit(
    name = "WarningManager",
    scope = ["//speed_limiter/common:speed_types"],
    tests = [":warning_manager_test"],
    unit_design = ["//speed_limiter/warning_manager/docs:unit_design"],
    visibility = ["//speed_limiter:__subpackages__"],
    implementation = [":warning_manager"],
)
