# Copilot instructions

Read [AGENTS.md](../AGENTS.md) first. It lists the commands, repository map, V-model workflow and
the actions AI assistants must not take.

- Safety-relevant C++ (`speed_limiter/`): follow `.github/skills/asilb-cpp-coding/SKILL.md`.
- Requirements, AoUs, design, FTA and assessments: follow `.github/skills/safety-sentinel/SKILL.md`
  and the synced `score-*` skills.
- Validate with `tools/quality/check.sh` (hermetic Bazel tools only) before proposing a change.
- Never weaken quality gates. Never claim evidence (tests, measures) that does not exist.
