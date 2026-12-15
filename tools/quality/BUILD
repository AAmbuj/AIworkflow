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

py_test(
    name = "coverage_gate_test",
    size = "small",
    srcs = ["coverage_gate_test.py"],
    deps = [
        ":coverage_gate_lib",
        requirement("pytest"),
    ],
)
