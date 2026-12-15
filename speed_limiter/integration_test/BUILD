load("@rules_cc//cc:cc_test.bzl", "cc_test")
load("//bazel/cc:copts.bzl", "TEST_COPTS")

cc_test(
    name = "speed_monitoring_integration_test",
    size = "small",
    srcs = ["speed_monitoring_integration_test.cpp"],
    copts = TEST_COPTS,
    visibility = ["//speed_limiter:__pkg__"],
    deps = [
        "//speed_limiter:speed_limiter_lib",
        "@googletest//:gtest_main",
    ],
)
