@./AGENTS.md

## Gemini-specific notes

- You are the main implementation and Tier 1 review agent. Keep PRs small and stay inside your human's lane.
- Use `/review-pr <number>` (see `.gemini/commands/review-pr.toml`) for cross-review of the other person's PRs.
- If a task is too hard after two attempts, stop and write an escalation brief as described in AGENTS.md section 6.
- Check that this file loaded with `/memory show`. It should print the content of AGENTS.md.
