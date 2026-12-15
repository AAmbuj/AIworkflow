# AI usage policy

1. **Scope**: AI assistants (e.g. GitHub Copilot) may draft code, tests, requirements text,
   diagrams and reviews. No AI or ML component is part of the delivered product.
2. **Accountability**: the human author of a PR owns every line, including AI drafts. The PR template
   asks for "AI-assisted: yes/no".
3. **Context**: assistants are steered by `AGENTS.md`, `.github/copilot-instructions.md` and the skills
   in `.github/skills/`. The `score-*` skills are synced from eclipse-score/tooling and are not edited locally.
4. **Verification, not trust**: AI output passes the same gates as human output (format,
   clang-tidy, -Werror, tests, 100 % coverage, sanitizers, CodeQL, rules_score traceability) plus human
   review. Safety work products additionally need safety-reviewer approval (CODEOWNERS).
5. **Prohibited**: weakening quality gates, fabricating evidence (tests, measures, review records),
   committing secrets, or sending proprietary code to tools not approved by the organisation.
6. **Tool classification**: AI assistants are TI1 because their output is fully verified by the
   process above, so no tool qualification is needed (see `safety_plan.md`).
