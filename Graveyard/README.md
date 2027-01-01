# Graveyard — retired files / quarantine

Anything an agent **removes** (obsolete docs, scripts, harness config, duplicate
skills, superseded designs) goes here instead of `git rm`, so nothing is
silently lost. See `AGENTS.md` §1 and `TODO.md` R12.

## Rules

1. Never `git rm` a file you are retiring during an agentic pass — `mv` it to
   `Graveyard/<original-relative-path>`, preserving its relative path.
   Example: `Docs/OldPlan.md` → `Graveyard/Docs/OldPlan.md`.
2. Add a one-line row to the table below with date, original path, and why.
3. Do not edit retired files in place. Do not re-use them as active config or docs.
4. `Graveyard/` is **never** loaded into agent context (not in `opencode.json`
   instructions) and is excluded from skills discovery.
5. Derek (project lead) alone may empty or delete `Graveyard/` (human gate R9).

## Retired files

| Date | Original path | Reason |
|---|---|---|
| — | *(empty)* | — |
