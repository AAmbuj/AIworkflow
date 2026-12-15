load("@py_deps//:requirements.bzl", "requirement")
load("@rules_python//python:py_binary.bzl", "py_binary")
load("@rules_python//python:py_library.bzl", "py_library")
load("@rules_python//python:py_test.bzl", "py_test")

py_library(
    name = "run_scenario_lib",
    srcs = ["run_scenario.py"],
    imports = ["../.."],
)

py_binary(
    name = "run_scenario",
    srcs = ["run_scenario.py"],
    args = ["--sim=$(rootpath //speed_limiter/sim:speed_limiter_sim)"],
    data = ["//speed_limiter/sim:speed_limiter_sim"],
)

py_test(
    name = "test_scenarios",
    size = "small",
    srcs = ["test_scenarios.py"],
    data = [
        "//speed_limiter/sim:speed_limiter_sim",
    ] + glob(["profiles/*.csv"]),
    deps = [
        ":run_scenario_lib",
        "@rules_python//python/runfiles",
        requirement("pytest"),
    ],
)
