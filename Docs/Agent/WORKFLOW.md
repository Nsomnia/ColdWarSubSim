# Agentic Development Workflow — how an LLM builds this game

> Read after `AGENTS.md` and `TODO.md`. This is the operating manual for
> autonomous / sub-agent driven development on ColdWarSubSim.

## 1. The loop (one task, one branch, one receipt)

1. **Orient (token-cheap):** `rtk tree`, `rtk git status`, read `TODO.md` §2–§3 and the
   single `Docs/` page for the task. Do not dump the whole repo.
2. **Pick** the first unblocked `P0` in `TODO.md` §3 (or `UI-*` / `M1-*` if you are
   working the main-menu fast path). Check §7 blockers and §4 human gates first.
3. **Branch:** `git checkout -b <id>-short-name` from an up-to-date `master`.
   Never commit unverified work straight to `master`.
4. **Implement** in C++ first, Blueprints/levels second, CSV data in
   `ColdWarSubSim/Content/Data/`, reproducible layout in
   `Tools/EditorPython/GenerateProject.py`.
5. **Verify** with the exact commands in `Docs/Agent/TOOLCHAIN.md`; record engine
   version, exit code, and log/test result. "Wrote the file" is not done.
6. **Document** in the same commit: `TODO.md` tick + evidence, affected `Docs/`,
   `AGENTS.md`/skill if workflow changed, and a `.review/<ID>-name.md` handoff
   card for user-testable items (R11).
7. **Commit** one concern per commit, then report in plain language to Derek.

## 2. Token efficiency (mandatory, see `AGENTS.md`)

`rtk` is installed on this host (`~/.local/bin/rtk`, v1.4.0) and should be
treated as the default wrapper for noisy commands. `pstack`, `caveman` or
equivalent compactors may be enabled by Derek; use them if on `PATH`.
- `rtk tree`, `rtk ls`, `rtk find`, `rtk git status`, `rtk git diff`, `rtk grep`,
  `rtk test`, `rtk err`, `rtk log`, `rtk gh`.
- Pipe UE build output through `rtk err` or `tail -50`; triage logs with
  `ue_log_digest.py` or `rtk log`.
- Never paste `ColdWarSubSim/Saved/Logs/*.log` or a full `git diff` into context.
- `Read` a specific slice of a file rather than whole generated CSVs/binaries.

## 3. Sub-agents & model choice

`opencode models` lists the live model catalogue; grep for `free`, `Free`, `FREE`
(e.g. `opencode models | grep -i free` → `opencode/*-free`, `kilo/...:free`,
`kilo/kilo-auto/free`, `kilo/nvidia/nemotron-*:free`, `openrouter/*:free`,
`amd/Hy4-flash`, `deepinfra/nvidia/*`). Use a **free model** for breadth
(searches, doc sweeps, log triage, asset audits, test-writing drafts) and a
strong model for architecture, C++ integration, and final verification.
Sub-agents may be spawned freely for independent workstreams (e.g. one per
`Docs/`, `Source/`, `SourceAssets/`, `Tools/` folder) — do not let two agents
edit the same file or share a live editor session without saying so first.
Derek also uses a **ChatGPT Plus ($20) / OpenAI** plan as a primary provider; when
a prompt originates there, that model can delegate sub-agents the same way.

## 4. Workstream ownership map (scales to a huge game)

| Folder | Owns | Typical agent task |
|---|---|---|
| `ColdWarSubSim/Source/ColdWarSubSim/<Module>/` | Gameplay C++ (`Core`, `Geo`, `Time`, `Submarine`, `Stations`, `Weapons`, `AI`, `Campaign`, `UI`, `Audio`) | One module or one class per task |
| `ColdWarSubSim/Content/Data/` | CSV data tables (source of truth; `Source`/`Notes` column mandatory) | Data entry + validation |
| `ColdWarSubSim/Content/<Area>/` | UE `.uasset`/`.umap` created via MCP/generator (Git LFS) | Level/Blueprint/material authoring |
| `ColdWarSubSim/Plugins/ColdWarSubSimTests/` | C++ automation tests | One test file per system |
| `Tools/EditorPython/` | Idempotent headless editor generator | Layout changes (must match MCP edits) |
| `Tools/` (other) | One-off build/geo/import/MCP helpers | Scripts + docs |
| `SourceAssets/` | Procedural Blender source + exports, per asset folder | One boat/prop/weapon per task |
| `Docs/Design/` | Gameplay design docs, numbered `NN-Name.md` | Design proposals |
| `Docs/Reference/` | Research, external projects, pipeline contracts | Research reports |
| `Docs/Agent/` | Harness, toolchain, workflow, skills index | Agent enablement |
| `Docs/ADR/` | Architecture Decision Records | Reversal of a prior decision |
| `Tests/` | Test plans | Plan ↔ implementation tracking |
| `Graveyard/` | Retired files (never deleted outright) | Quarantine, see `Graveyard/README.md` |
| `.review/` | Completed tasks awaiting Derek's playtest | Review handoffs, see `.review/README.md` |

## 5. Editing the harness itself

Agents **may** freely create, rewrite, split, or delete `AGENTS.md`, `CLAUDE.md`,
`GEMINI.md`, `.goosehints`, skills under `.agents/skills/` (mirrored to
`.claude/skills/`), `Tools/`, and `Docs/Agent/` when the workflow improves —
**but anything removed must be moved to `Graveyard/` preserving its relative
path**, with a row in `Graveyard/README.md`. Keep `opencode.json`, `.mcp.json`,
`.codex/config.toml`, `.kiro/settings/mcp.json`, `.claude/settings.json` in sync
when changing instructions or MCP config.

## 6. Completion & review handoff (R11)

When an agent considers a `TODO.md` task done:
1. Tick `[x]` in `TODO.md` and append date + evidence (R1). **Never delete
   completed rows** — only Derek removes them (R2).
2. For anything a human should playtest (menu, controls, dive loop, map,
   visuals, audio), write a short handoff card in `.review/` named
   `<ID>-short-name.md` using `.review/README.md`. Include what changed,
   exact engine version + verification command/result, how to test, and what
   to look/feel for.
3. Tell Derek in plain language which card to open and how to test it.
