# AGENTS.md — ColdWarSubSim (UE5.9 + Blender, LLM-built)

**Read first, token-efficiently:** `AGENTS.md` → `TODO.md` §2–§3 →
`Docs/Agent/WORKFLOW.md` & `Docs/Agent/TOOLCHAIN.md` → the single `Docs/`
page for your task. Map: `Docs/Reference/REPO-MAP.md`.

The project owner is **Derek (Nsomnia), Captain Nsomnia under Tek Game Studio**.
He orchestrates; he is not a C++/UE expert — explain what you did in plain
language, name the files you changed, and never claim something is verified
until it has actually built and run (engine version + exit code + log/test
result — say whether headless or GUI editor/PIE). **Ultimate goal: the entire
game is developed by LLMs, autonomously, one verified task at a time.**

## 1. Harness & document authority (agents MAY edit these)

- `AGENTS.md` (root, canonical), `CLAUDE.md`, `GEMINI.md`, `.goosehints`,
  `.agents/skills/` (canonical) and `.claude/skills/` (mirror), `opencode.json`,
  `.mcp.json`, `.codex/config.toml`, `.kiro/settings/mcp.json`,
  `.claude/settings.json`, `Docs/Agent/`, and `TODO.md` are **living agent
  infrastructure**. You may create, rewrite, reorganise, or improve them as
  needed to make autonomous development smoother.
- **Removed-file rule (mandatory):** if you remove/replace any file or skill,
  **move it to `Graveyard/<original-relative-path>`** and add a row to
  `Graveyard/README.md` — never silently `git rm` it. Only Derek may empty
  `Graveyard/`.
- **Review handoff rule (mandatory):** when you deem a `TODO.md` task
  complete for Derek's review, write a short card in `.review/<ID>-name.md`
  (template: `.review/README.md`) so he knows how to test that it was done
  sufficiently. Ticking `[x]` alone is not a handoff.
- Keep harness mirrors in sync when you change instructions/config.

## 2. Token efficiency (mandatory)

Be token-efficient whenever possible. `rtk` (v1.4.0, `~/.local/bin/rtk`) is
installed and available by default; treat it as the wrapper for noisy commands:
`rtk tree`, `rtk ls`, `rtk find`, `rtk git status`, `rtk git diff`, `rtk grep`,
`rtk gh`, `rtk err`, `rtk test`, `rtk log`, `rtk json`. Derek may also enable
`pstack`, `caveman` or similar compactors — use them if present on `PATH`.
Pipe UE build output through `rtk err`, triage logs with `ue_log_digest.py`,
and read specific slices of files rather than dumping whole logs/diffs.
Every tool call should buy the maximum information for the fewest tokens.

## 3. Sub-agents & models (free + paid)

You **can and should create sub-agents** when work splits cleanly (docs vs C++
vs assets vs tests vs GitHub research). One folder/module per sub-agent; never
two agents writing the same file or driving the same live editor/Blender session.

Use `opencode models` to discover models; grep for free tiers:
`opencode models | grep -iE 'free'` → includes `opencode/*-free`,
`kilo/kilo-auto/free`, `kilo/~recursive/flint-latest:free`,
`kilo/nvidia/nemotron-*:free`, `openrouter/*:free`, plus `amd/*` and
`deepinfra/nvidia/*` options. **Use free models for breadth** (searches,
doc sweeps, log triage, asset audits, draft tests) and a strong model for
architecture, C++ integration and final verification.

Derek also uses an **OpenAI ChatGPT Plus ($20) paid plan** as a primary
provider: if a task prompt arrives from ChatGPT/OpenAI, that model is the
primary and may spawn sub-agents the same way.

## 4. Tooling an agent has (full details: `Docs/Agent/TOOLCHAIN.md`)

| Tool | How to use it |
|---|---|
| **UE 5.9.0** at `/opt/unreal-engine` | Build: `Build.sh ColdWarSubSimEditor Linux Development -Project=... -WaitMutex`; headless commandlet / automation tests via `UnrealEditor-Cmd`; launcher `./Tools/launch_ue.sh [--mcp\|--headless\|--dry-run]` |
| **Unreal MCP** (`127.0.0.1:8000/mcp`) | Built-in UE 5.9 server, loopback/no auth; `list_toolsets`, `describe_tools`, `call_tool`, `execute_python`. Field lessons: `.agents/skills/unreal-5-9/SKILL.md` + `Tools/MCP/README.md`. |
| **Blender 5.3.1 + MCP** | Addon `mcp-for-blender` (`localhost:9876`): `get_addon_status`, `get_scene_info`, `look`, `execute_blender_code` (full `bpy`). Reproducible builds: `./Tools/nautilus.sh {all,check}`; scripts are source of truth. |
| **Blender→UE contract** | Metres → cm (1 m = 100 UU; verify a 1 m cube); Apply transforms; −Z fwd / Y up; Face smoothing; `SM_*` per part; `UCX_*` collision; `Socket_<Station>`. See `Docs/Reference/Blender-UE5-Pipeline.md`. |
| **Git LFS 3.8.1** | `.uasset/.umap/.fbx/.blend/.obj/.png/...` are LFS-tracked (`.gitattributes`); `git lfs install` per clone. |
| **`rtk`, `gh`, `opencode models`** | Compact CLI output, GitHub reference research (`Docs/Reference/External-Projects-Research.md`), model discovery. |
| **Skills** | `.agents/skills/` canonical, mirrored to `.claude/skills/`; index in `Docs/Agent/SKILLS.md`. Load `coldwarsubsim-dev` always, `unreal-5-9` for editor work. |

## 5. What this is & where it is going

A Cold War submarine simulator for UE5, continuing *Silent Service*, *Silent
Hunter*, *688(I)*, *Dangerous Waters*, *Red Storm Rising* / *Cold Waters* and
*Wolfpack*. You begin as captain of USS Nautilus (SSN-571) in 1954; the
player may serve the US Navy or the Soviet Navy in an alternate Cold War that
turns hot. Campaign horizon **1954–1991, phased**: baseline 1954–1962
(M1–M4), extended eras M5 (1963–79) and M6 (1980–91), everything
date-gated by historical year. Walkable boat (first person inside *and*
outside views, port/harbour, vehicle views, tactical map views), every
station operable, dynamic campaign, global ocean with time compression for
thousand-kilometre voyages.

**Status:** pre-alpha vertical slice in progress. Verified on this Linux host
with UE 5.9.0: geodetic math, `GenerateProject.py`, Nautilus FBX import and
assembly, built-in Water plugin `UOceanManager`, dive model and operable
helm/dive stations. **Written, not yet compiled or run** (merged from
`m1/title-screen` 2026-12-27): procedural title screen
(`UI/MainMenuHUD`, `Core/MainMenuGameMode`), `UColdWarGameInstance` menu
choices, plugin-free swell fallback in `UOceanManager`, and the generator's
`MainMenu`/`GrotonHarbour` shells — see `TODO.md` §0 / `M1-06`.
Design: `Docs/00-Vision.md` → `Docs/12-Roadmap.md` → `Docs/13-Setup-Guide.md`;
`Docs/14-Water-Terrain-Research.md` holds water/terrain evidence.

## 6. Repository layout & granularity

See `Docs/Reference/REPO-MAP.md`. Short version:
`ColdWarSubSim/` = UE project (Source/ColdWarSubSim/{Core,Geo,Time,Submarine,
Stations,Weapons,AI,Campaign,UI,Audio}, Content/{Maps,Blueprints,UI,Data,...},
Plugins/ColdWarSubSimTests); `SourceAssets/` = procedural Blender source per
asset; `Tools/` = reproducible generators/scripting; `Docs/{Design,Reference,Agent,ADR}`;
`Tests/` = test plans; `Graveyard/` = retired files; `.review/` = user handoffs;
`Reference/` & `scratch/` = git-ignored local-only material.

New work goes in the matching domain folder — no loose files at any root.
Name assets with UE prefixes (`SM_`, `M_`, `BP_`, `WBP_`, `DT_`, `UCX_`, …).
CSV data tables in `ColdWarSubSim/Content/Data/` are the source of truth
(every row carries `Source`/`Notes`); generated `.uasset`s follow
`Tools/EditorPython/GenerateProject.py`.

## 7. Coding & verification conventions

- C++ boilerplate style: purpose comment on every class, `UPROPERTY` for
  tunables (**always inline-initialize scalar UPROPERTYs** — UE 5.9 logs
  `LogClass: Error` otherwise), stub bodies returning safe defaults with a
  `UE_LOG` TODO note. C++ first, Blueprints second.
- Includes: module root on include path, so `"Geo/GeodeticPosition.h"`, own
  `.cpp` includes its header by basename.
- Docs first for design changes: update `Docs/` in the same commit; ADR in
  `Docs/ADR/` if reversing a prior decision.
- Reproducible layout changes belong in `Tools/EditorPython/GenerateProject.py`,
  not only interactive MCP sessions.
- **Done means verified** (TODO R1): engine version, exit code, log/test
  result, and stated headless vs GUI/PIE. Never present a plan, file listing,
  or successful tool call as a verified build.

## 8. TODO protocol (R1–R12)

`TODO.md` is the single source of truth for sequencing. Pick the first unblocked
`P0` in §3 NOW queue, one task per branch/commit; if front items are
HUMAN-owned and no human is available, take the LLM next action (`UI-01` /
`M1-03`). **Only Derek removes completed items** (R2): tick `[x]` with
date + evidence, never delete/reword away completed rows. Refactor freely
provided builds/tests pass and docs stay in sync (R3). Add a `.review/` card
when a task is ready for Derek to playtest (R11).

## 9. Human gates (never bypass)

Plugin purchases (`DEC-02/03`), engine pin (`DEC-01`), merges to `master`,
secret/token handling, removing completed TODO entries or emptying `Graveyard/`.

## 10. Design decisions (do not relitigate without asking Derek)

- **World scale:** authoritative position is geodetic `double` lat/long/depth;
  rendered world is a local ENU frame near the player with origin rebasing.
  Never model the whole planet as one World Partition level (`Docs/03`).
- **Ocean:** spike-first, not buy-first (`Docs/14`): built-in Water plugin for
  M1; Oceanology + NWH DWP2 only after a verified build for the pinned
  engine and a passed `WTR-01` spike. Gameplay talks to `UOceanManager`,
  never a vendor plugin directly (R8).
- **Time:** custom campaign clock + transit/dead-reckoning at 32x–4096x;
  `SetGlobalTimeDilation` only for 0.25x–4x (`Docs/06`).
- **Coastline/bathymetry:** Natural Earth (public domain) + GEBCO
  (CC BY 4.0). OSM only for harbour reference until ODbL cleared. Raw GIS
  data stays out of the repo.
- **Era discipline:** per-year gating across 1954–1991 (baseline 1954–62 in
  M1–M4; M5/M6 extend it). Nautilus has 6 bow tubes, no deck gun,
  no stern tubes. Mk 48 (1972), Tartus (1971), Tu-142 (1968), P-3
  (Aug 1962) enter play only in/after their historical year (`Docs/04`).
- **Donation claim:** do NOT assert SubSim/Neal Stevens donated to this
  project — checked Nov 2026, not found (`Docs/11`).

## 11. Do not touch

- **`archive/2015-legacy` / `archive/2015-legacy-backup`** — the complete
  2015 tree (commit `2e5cfcd`, 37 commits, ~2 GB) was removed from the
  remote; snapshot at `$HOME/Documents/coldwar-archive-2015-legacy.tar.zst`.
  Legacy content is reference-only, never committed to `master` or shipped.
  Do not push the backup branch.
- **Legacy folders** (`Reference Material/`, `Possible Assets/`,
  `Models Rigs Animations/`, `.blend Files/`, `UI Design/`, `UV Unwraps/`,
  `gameMain/`, `Misc or Not Yet Sorted/`) — if they appear, they are legacy.
- **`LICENSE`** — MIT (Derek's choice, Nov 2026). Do not revert to GPLv2.
- **Do not commit** raw GIS data, `.umap`/`.uasset` binaries you did not
  create in the editor, build output (`Binaries/`, `Intermediate/`, `Saved/`,
  `DerivedDataCache/` — git-ignored), purchased marketplace assets, or
  credentials. Binary game assets go through Git LFS.
- **Third-party GitHub projects** in `Docs/Reference/External-Projects-Research.md`
  are research only until licence-audited (`REF-02`); GPL code never enters
  MIT `Source/`.
