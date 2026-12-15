load("@rules_cc//cc:cc_binary.bzl", "cc_binary")
load("//bazel/cc:copts.bzl", "TEST_COPTS")

# QM host simulation driver; not part of the SEooC and excluded from coverage.
cc_binary(
    name = "speed_limiter_sim",
    srcs = ["speed_limiter_sim.cpp"],
    copts = TEST_COPTS,
    visibility = ["//tools/sim:__pkg__"],
    deps = ["//speed_limiter:speed_limiter_lib"],
)
