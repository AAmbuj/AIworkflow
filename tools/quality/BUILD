load("@py_deps//:requirements.bzl", "requirement")
load("@rules_python//python:py_binary.bzl", "py_binary")
load("@rules_python//python:py_library.bzl", "py_library")
load("@rules_python//python:py_test.bzl", "py_test")

py_library(
    name = "coverage_gate_lib",
    srcs = ["coverage_gate.py"],
    imports = ["../.."],
    deps = [requirement("pyyaml")],
)

py_binary(
    name = "coverage_gate",
    srcs = ["coverage_gate.py"],
    args = [
        "--thresholds=$(rootpath //quality/coverage:thresholds.yaml)",
        "--justifications=$(rootpath //quality/coverage:coverage_justifications.yaml)",
    ],
    data = [
        "//quality/coverage:coverage_justifications.yaml",
        "//quality/coverage:thresholds.yaml",
    ],
    deps = [requirement("pyyaml")],
)

py_library(
    name = "safety_sentinel_lib",
    srcs = ["safety_sentinel.py"],
    imports = ["../.."],
)

# Run with `bazel run` so it checks the source tree (BUILD_WORKSPACE_DIRECTORY).
py_binary(
    name = "safety_sentinel",
    srcs = ["safety_sentinel.py"],
    args = ["--seooc=speed_limiter"],
)

py_test(
    name = "safety_sentinel_test",
    size = "small",
    srcs = ["safety_sentinel_test.py"],
    deps = [
        ":safety_sentinel_lib",
        requirement("pytest"),
    ],
)

py_test(
    name = "coverage_gate_test",
    size = "small",
    srcs = ["coverage_gate_test.py"],
    deps = [
        ":coverage_gate_lib",
        requirement("pytest"),
    ],
)
