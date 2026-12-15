load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("//bazel/cc:copts.bzl", "SAFETY_COPTS")

# Shared value types of the speed_limiter public API (header-only).
cc_library(
    name = "speed_types",
    hdrs = ["speed_types.h"],
    copts = SAFETY_COPTS,
    visibility = ["//speed_limiter:__subpackages__"],
)
