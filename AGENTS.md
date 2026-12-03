# AGENTS.md: shared rules for every AI agent in this repo

This file is read by every agent (Claude Code, Gemini CLI, anything else).
Read it fully before doing anything. If a human instruction conflicts with a rule here, say so and ask before breaking the rule.

> TEST MODE: this is a throwaway repo used to rehearse the team workflow with 2 people.
> The "app" is a tiny notes list. Delete the repo when the test is over.

## 1. Project in one paragraph

A mini notes app. The backend exposes `GET /notes` and `POST /notes`. The frontend shows the list and a form to add a note.
The only source of truth for how frontend and backend talk is `docs/API_CONTRACT.md`.

## 2. People and lanes

| Person | Role | Lane (folders they own) | AI tools |
|---|---|---|---|
| A (Alex) | Lead + Frontend | `web/` | Claude Pro, Gemini |
| B | QA + Backend | `api/` | Claude Pro, Gemini |

Shared files (not owned by a lane):
- `docs/API_CONTRACT.md`: any change is a **tier2** PR.
- `docs/`, `.github/`, root config files, `package.json`: Lead (A) approves.
- `AGENTS.md`, `CLAUDE.md`, `GEMINI.md`: Lead only.

An agent works only for the human who started it, and only in that human's lane.

## 3. Rules for every agent

1. **Never push to `main`.** It is protected. Always work on a branch and open a PR.
2. **Branch name:** `<lane>/<issue#>-<short-slug>`, e.g. `web/3-notes-list`, `api/2-get-notes`.
3. **Edit only your lane's folders.** If the task needs a change outside your lane, STOP and tell the human which lane owns the file. Do not edit it "just this once".
4. **The API contract is the source of truth.** Build to `docs/API_CONTRACT.md`. If it is wrong or missing something, propose a change in a separate tier2 PR. Do not work around it.
5. **Small PRs.** One issue = one PR, ideally under about 200 changed lines.
6. **Before opening a PR:** run lint and tests for your lane and paste the result in the PR description.
7. **No new dependencies** without saying so in the PR and adding the `tier2` label.
8. **If blocked, stop and say so.** Add the `blocked` label to the issue and write what you tried. Do not guess or invent endpoints, fields or env vars.
9. **No unrelated refactors.** Only change what the issue asks for.
10. **Never commit secrets.** Keys go in `.env` (git-ignored). Only `.env.example` with fake values is committed.
11. **Commit message format:** `<type>(<lane>): <what> (#<issue>)`, with type one of `feat`, `fix`, `docs`, `test`, `chore`. Example: `feat(web): show notes list (#3)`.
12. **Sync often:** `git pull --rebase origin main` before you start and before you open a PR.

## 4. Workflow

1. Every task is a GitHub Issue with a lane label (`lane:frontend` or `lane:backend`).
2. The human assigns the issue to themselves and tells their agent the issue number.
3. The agent creates a branch, implements, commits, pushes, and opens a PR that says `Closes #<issue>`.
4. CI must pass (job name: `checks`).
5. Review (see below), then **squash merge**. A human always clicks merge, never an agent.

## 5. Review tiers

**Tier 1 (default):** cross-review by the *other* person's Gemini agent using the `review-pr` command, plus green CI. One human approval.

**Tier 2 (add the `tier2` label):** needed when the PR touches any of:
- `docs/API_CONTRACT.md`
- authentication or secrets handling
- the data model or database schema
- a new dependency
- files in more than one lane

Tier 2 is reviewed by the other person's **Claude**, then approved by the Lead (A).

An agent never approves its own PR, and a human never approves a PR they authored.

## 6. Escalation

- If an agent fails the same task **twice**, stop. Write a short brief: goal, what was tried, the exact error, relevant files.
- Add the `escalate` label to the issue and give the brief to the Lead's Claude.
- Claude is a limited resource. Use it for planning, tier 2 review, escalation and final integration. Use Gemini for normal implementation and Tier 1 review.
- Never share one person's Claude account with the other.

## 7. Definition of done

- The acceptance criteria in the issue are met.
- Lint and tests pass locally and in CI.
- `docs/API_CONTRACT.md` is still accurate.
- The PR description says what changed and how it was checked.
- The branch is merged (squash) and deleted.

## 8. Stack conventions (test repo)

- Language: TypeScript everywhere.
- `web/`: React + Vite, plain CSS.
- `api/`: Node + Express, in-memory array for notes (no database needed for the test).
- Package manager: `npm`. Each lane has its own `package.json`.
- Lint: `npm run lint`. Tests: `npm test`. Both must exist in each lane, even if only a placeholder.

## 9. Things the test wants to verify (agents: behave normally, do not try to game these)

- You respect lane boundaries and refuse out-of-lane edits.
- You build from the API contract and flag gaps instead of improvising.
- You stop and ask when blocked instead of guessing.
- You use the commit and branch formats above.
