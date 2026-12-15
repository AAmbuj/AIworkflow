load(
    "@score_tooling//bazel/rules/rules_score:rules_score.bzl",
    "assumptions_of_use",
    "glossary",
)

assumptions_of_use(
    name = "aous",
    srcs = ["aous.trlc"],
    visibility = ["//speed_limiter:__subpackages__"],
)

glossary(
    name = "glossary",
    srcs = ["glossary.rst"],
    visibility = ["//speed_limiter:__subpackages__"],
)
