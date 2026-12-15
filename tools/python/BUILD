load("@rules_python//python:pip.bzl", "compile_pip_requirements")

# `bazel run //tools/python:requirements.update` re-locks with hashes using the
# hermetic interpreter; `bazel test //tools/python:requirements_test` checks drift.
compile_pip_requirements(
    name = "requirements",
    src = "requirements.in",
    requirements_txt = "requirements_lock.txt",
)
