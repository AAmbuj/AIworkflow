# Execution and target platform for host simulation builds. Constraint-based so
# that only the hermetic toolchains registered in MODULE.bazel can be selected.
platform(
    name = "linux_x86_64",
    constraint_values = [
        "@platforms//cpu:x86_64",
        "@platforms//os:linux",
    ],
    visibility = ["//visibility:public"],
)
