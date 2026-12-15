load("@score_tooling//skills_sync:sync_skills.bzl", "sync_skills")

exports_files(["ruff.toml"])

# Syncs the score_tooling agent skills into .github/skills (bazel run //:sync_skills).
sync_skills()

alias(
    name = "format",
    actual = "//quality/format:format",
)

alias(
    name = "format.check",
    actual = "//quality/format:format.check",
)
