# AGENTS.md — ColdWarSubSim (UE5 reboot)

Read this first. Short brief for any coding agent starting work on this
repo cold. The project owner is Derek (Nsomnia), Captain Nsomnia under
Tek Game Studio. He orchestrates; he is not a C++/UE expert — explain
what you did in plain language, name the files you changed, and never
claim something is verified until it has actually built and run in the
editor on his machine (or, for headless checks on this Linux host, until
the engine target builds with exit 0 and the log shows no unexpected errors
— say which one it was).

## What this is

A Cold War submarine simulator for UE5, continuing the classic line of
*Silent Service*, *Silent Hunter*, *688(I)*, *Dangerous Waters*,
*Red Storm Rising* / *Cold Waters* and *Wolfpack*. You begin as captain of
USS Nautilus (SSN-571) in 1954; the player may serve the US Navy or the
Soviet Navy in an alternate Cold War that turns hot. Campaign horizon is
**1954–1991, phased**: baseline 1954–1962 (M1–M4), extended eras M5
(1963–79) and M6 (1980–91), everything date-gated by historical year.
Walkable boat (first person inside *and* outside views), every station
operable, dynamic campaign, global ocean with time compression for
thousand-kilometre voyages. See `Docs/14-Water-Terrain-Research.md` for
the water/terrain evidence and `TODO.md` for the task queue.

**Status: skeleton / pre-production.** Design docs, `.uproject`, C++
boilerplate classes, data tables and pipeline notes exist. The C++ editor
target builds on the Linux host with UE 5.9.0 (`/opt/unreal-engine`) and
loads headless via the Python commandlet; the GUI editor has not yet been
opened on a desktop and nothing is playable. Verified headless/editor so far:
geodetic math (`UGeoCoordinateSubsystem`), the `GenerateProject.py` skeleton,
the Nautilus FBX import, `UOceanManager` on the built-in Water plugin, the dive
model and the operable helm/dive stations. Merged into `master` on 2026-12-27
and **written, not yet compiled or run**: the procedural title screen
(`UI/MainMenuHUD`, `AMainMenuGameMode`), the `UColdWarGameInstance` menu
choices and the plugin-free swell fallback in `UOceanManager`. Verify them on
the Linux host before relying on them — `TODO.md` §0 lists the exact
verified/unverified state.

## Layout

- `Docs/` — the design. Start with `00-Vision.md`, then `12-Roadmap.md`
  (milestones M0–M6, gated on desktop verification) and `13-Setup-Guide.md`.
  `09-Tech-Stack.md` holds the ranked engine/plugin decisions; `14`–`16`
  hold the water/terrain research, legacy intake and dive model.
- `ColdWarSubSim/` — the UE project. `.uproject` (EngineAssociation 5.9 on
  this host; originally authored for 5.8 — see `TODO.md` open decisions;
  Water, PythonScriptPlugin, EditorScriptingUtilities, ModelContextProtocol
  and AllToolsets enabled), `Config/`, `Source/ColdWarSubSim/` (module + C++
  classes under Core, Geo, Time, Submarine, Stations, Weapons, AI, Campaign,
  UI, Audio — now including the dive model, main-menu game mode/HUD, and
  `Core/DataTableRows.h`), `Content/` (some editor-made maps, Blueprints,
  meshes and DataTables through LFS, plus the CSV data tables).
- `ColdWarSubSim/Content/` — mostly **README stubs only.** Real `.umap`,
  `.uasset`, `.fbx`, `.blend` files are created through the editor/Blender
  and go through Git LFS (`.gitattributes`). Never hand-write binary files.
- `ColdWarSubSim/Content/Data/` — CSV data tables (submarines, torpedoes,
  naval bases, aircraft, surface ships, coastal batteries, missions).
  Keep data here, not hard-coded. Every row carries a Source/Notes column.
- `Blender/` — Nautilus re-export pipeline from the 2015 `.blend` files
  (those live on `archive/2015-legacy`). `.agents/skills/coldwarsubsim-dev`
  holds the workflow brief.
- `SourceAssets/` — reproducible **source assets** (procedural Blender
  scripts + exports, LFS binaries).  First entry:
  `SourceAssets/Boats/USS_Nautilus_SSN571/` — first-pass exterior
  (26 meshes, 25,586 tris LOD0, per-part FBX, LOD1/2, convex collision,
  renders; see its `README.md`; build via `./Tools/nautilus.sh all`).
  Verified headless in Blender 5.3.1 only — not yet imported in UE.
- `Reference/` — local reference material (blueprints/photos, 24 MB),
  **git-ignored**, reference-only; never commit or ship.  (Former 2015
  `Reference Material/` folder is gone from `master`.)
- `Tools/` — geo-data pipeline stubs, headless Editor Python generator
  (`Tools/EditorPython/GenerateProject.py`), Unreal/Blender MCP notes
  (`Tools/MCP/README.md`).
- `Tests/` — automation test plan (geodetic round-trip, dead reckoning,
  ballast, TDC, detection model). No test code exists yet.
- `MIGRATION.md` — what the 2015 legacy tree was and how it was archived.
- `TODO.md` — current status, next tasks, human installs needed.
- `opencode.json`, `.mcp.json`, `.agents/`, `.claude/`, `.codex/`,
  `.kiro/` — AI harness config and skills (see below).

## AI harness / tooling

- **Unreal Editor MCP** (built-in UE 5.9 Experimental, plugins enabled in
  `.uproject`): `http://127.0.0.1:8000/mcp`, loopback only, no auth.
  Auto-starts in 5.9; tool-search mode exposes 4 meta-tools
  (`list_toolsets`, `describe_toolsets`, `describe_tools`, `call_tool`).
  Config + skills are wired for OpenCode, Claude Code, Codex, Antigravity
  (`.agents/mcp_config.json`), Kiro.
- **Blender MCP** (`ahujasid/mcp-for-blender`, v2.7.0): server via
  `/usr/bin/uvx --python 3.11 mcp-for-blender`, addon
  `blender_mcp.py` installed under `~/.config/blender/5.3/scripts/addons`;
  enable "Interface: MCP for Blender" once in Blender.
- **Skills**: `.agents/skills/` is canonical (mirrored to `.claude/skills`
  for Claude Code): `coldwarsubsim-dev` (project workflow), Epic's
  `unreal-mcp`, `unreal-skill`, `create-toolset`; `unreal-5-9` field guide
  from `chongdashu/unreal-5.9-skill`. Engine AgentTools live at
  `/opt/unreal-engine/Engine/Extras/AgentTools/`.
- **Headless verification commands** are listed in `TODO.md` and
  `Docs/13-Setup-Guide.md`. Use `-AgentMode -nullrhi -unattended` and
  read exit codes + `Saved/Logs/ColdWarSubSim.log`.

## Do not touch

- **`archive/2015-legacy`** — the complete 2015 tree (commit `2e5cfcd`,
  37 commits, ~2 GB) has been **removed from the remote** to keep plain
  `git clone` small (~master only). A compressed snapshot of the branch
  working tree is saved at
  `$HOME/Documents/coldwar-archive-2015-legacy.tar.zst` (zstd, 1.7 GB).
  A local backup branch `archive/2015-legacy-backup` tracks the original
  `2e5cfcd` as a safety net — do not push it. Legacy content is
  reference-only, never committed to `master` or shipped.
- **Legacy folders** (`Reference Material/`, `Possible Assets/`,
  `Models Rigs Animations/`, `.blend Files/`, `UI Design/`, `UV Unwraps/`,
  `gameMain/`, `Misc or Not Yet Sorted/`) no longer exist on `master`. If
  they appear again in a working tree, they are legacy — restore from the
  tarball or local backup branch for reference reads only.
- **`LICENSE`** — MIT (Derek's choice, Nov 2026). Do not revert it to the
  old GPLv2. Third-party BlendSwap assets in the legacy archive carry
  their own licences — see `Docs/10-Data-Sources.md`.
- **Do not buy plugins.** Oceanology (~$189), NWH DWP2 (~$28) and any
  other Fab purchase needs Derek's approval first; verify a UE 5.9 build
  exists before recommending one. Cesium for Unreal is free.
- **Do not commit** raw GIS data, `.umap`/`.uasset` binaries you did not
  create in the editor, build output (`Binaries/`, `Intermediate/`,
  `Saved/`, `DerivedDataCache/` — all git-ignored), or credentials.
  Binary game assets go through Git LFS (`git lfs install` per clone).

## Current asset status (2026-12-24)

First-pass procedural Nautilus exterior exists under
`SourceAssets/Boats/USS_Nautilus_SSN571/` (hero asset, 26 parts).  Pipeline:
`./Tools/nautilus.sh {textures,build,renders,export,check,all}`.  Imported into
UE 5.9 headless/live-editor at the correct scale (`M0-05`, `Content/Meshes/Nautilus/`).
Next for the asset: texture/UV pass, real per-part pivots and masts (see `TODO.md`).

## First tasks (M0 verification, in order)

1. Read `TODO.md` and `Docs/12-Roadmap.md`; check `git log` is clean
   (`master` history starts at `41b5a47` skeleton on clean history, plus the
   2026-12-27 merges). The 2015 archive branch is gone from the remote — use
   the tarball or the local `archive/2015-legacy-backup` for reference reads.
2. Confirm the engine version (`/opt/unreal-engine/Engine/Build/Build.version`
   = UE 5.9.0 on this host; record exact version in `Docs/13-Setup-Guide.md`).
   Decide whether to stay on 5.9 or install 5.8.3 (see `TODO.md`).
3. Build the `ColdWarSubSimEditor` target with
   `/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ...`.
4. Open `ColdWarSubSim/ColdWarSubSim.uproject` in the GUI editor on a
   desktop (or `./Tools/launch_ue.sh`); record every first-open warning. The
   startup map is the existing empty `/Game/Maps/Transition`; `MainMenu` and
   `GrotonHarbour` only exist after the generator runs. Fix or file each
   warning before M1.
5. Start the editor with Unreal MCP running; verify `list_toolsets` and a
   read-only `execute_python` call. Enable Blender addon and verify
   `get_scene_info`. Record results in `TODO.md`.
6. Run `Tools/EditorPython/GenerateProject.py` headless; it is implemented and
   verified for folders/DataTables/Blueprints plus the `OpenOcean` map. The
   `MainMenu`/`GrotonHarbour` shells and the two menu Blueprints added by the
   m1 merge have not been run yet — re-run and read `Saved/GenerateProjectResult.json`.
7. Run the checks in `Tests/` as they are implemented. Record results in
   `Docs/12-Roadmap.md` by ticking M0 boxes only when verified.
8. Commit early and small, one concern per commit, on a branch — never
   straight to `master` with unverified code. Derek merges when he says so.

## TODO protocol (how agents pick and close work)

`TODO.md` is the single source of truth for sequencing. Its rules R1–R10
bind every agent:

- **Pick** the first unblocked task in the TODO §3 NOW queue (IDs like
  `GEO-01`, `WTR-01`, `DEC-01`). If the front items are HUMAN-owned and no
  human is available, take the marked LLM next action (`GEO-01`).
- **Refactor freely**: you may rename/move/split/merge classes, folders,
  and open tasks, provided build/tests pass and docs are updated in the
  same commit (TODO R3).
- **Only Derek removes completed items.** Tick tasks `[x]` with date +
  evidence; never delete, reword away, or bulk-clean completed rows
  (TODO R2). Derek alone archives/removes finished entries.
- **Done means verified** (TODO R1): engine version, exit code, log/test
  result — and say GUI-editor vs headless. Never present a plan or a
  file listing as a verified build, and never tick M0–M6 roadmap boxes
  that were not actually exercised.
- **Human gates** (never bypass): plugin purchases (`DEC-02/03`), engine
  pin (`DEC-01`), merges to `master`, secret/token handling, removing
  completed TODO entries.

## Design decisions (do not relitigate without asking Derek)

- **World scale:** authoritative position is geodetic `double`
  lat/long/depth; the rendered world is a local ENU frame near the
  player with origin rebasing. Never model the whole planet as one
  World Partition level. See `Docs/03-World-Ocean.md`.
- **Ocean:** **spike-first, not buy-first** (2026-12-24 research,
  `Docs/14-Water-Terrain-Research.md`): built-in Water plugin for the M1
  slice; Oceanology (primary candidate) + NWH DWP2 only after a verified
  build for the pinned engine version and a passed `WTR-01` spike.
  Cesium v2.32 supports UE 5.6–5.8 only — engine pin is `DEC-01`.
  Gameplay talks to `UOceanManager`, never a vendor plugin directly.
- **Time:** custom campaign clock + transit/dead-reckoning mode at
  32x–4096x. `SetGlobalTimeDilation` only for 0.25x–4x. See
  `Docs/06-Time-Compression.md`.
- **Coastline/bathymetry:** Natural Earth (public domain) + GEBCO
  (CC BY 4.0). OSM only for harbour reference until its ODbL implications
  are cleared. Raw GIS data stays out of the repo.
- **Era discipline:** per-year gating across 1954–1991 (baseline
  1954–1962 in M1–M4; M5/M6 extend it). Nautilus has 6 bow tubes, no
  deck gun, no stern tubes. Mk 48 (1972), Tartus (1971), Tu-142 (1968)
  enter play only in/after their historical year — they are date-gated,
  not banned forever, and never in the 1954 baseline. Anachronism traps
  are listed in `Docs/04-Ships-Submarines.md`.
- **Donation claim:** do NOT assert SubSim/Neal Stevens donated to this
  project. Checked Nov 2026 across both SubSim threads — not found.
  Documented SubSim funding is Wolfpack and Projekt Messerwetzer only.
  See `Docs/11-History-Legacy.md`.

## Conventions

- C++ boilerplate style: purpose comment on every class, `UPROPERTY`
  for tunables (always initialize scalar UPROPERTYs inline — UE 5.9 logs
  `LogClass: Error` otherwise), stub bodies returning safe defaults with a
  `UE_LOG` TODO note. Keep that style when filling stubs in.
- Includes: module root is on the include path (`PublicIncludePaths.Add(ModuleDirectory)`
  in `ColdWarSubSim.Build.cs`), so headers use `"Geo/GeodeticPosition.h"` and own
  `.cpp` files include their own header by basename.
- Docs first for design changes: if a change alters a decision in
  `Docs/`, update the doc in the same commit.
- Never present a plan, a file listing, or a successful tool call as a
  verified build. Verification means: built cleanly on a stated engine
  version, and where relevant run in the editor — record the version.
