# AGENTS.md — ColdWarSubSim (UE5 reboot)

Read this first. It is the brief for any coding agent (including opencode)
starting work on this repo cold, on a desktop with Unreal Engine 5.8
installed. The project owner is Derek (Nsomnia), Captain Nsomnia under
Tek Game Studio. He orchestrates; he is not a C++/UE expert — explain
what you did in plain language, name the files you changed, and never
claim something is verified until it has actually built and run in the
editor on his machine.

## What this is

A Cold War submarine simulator for UE 5.8, continuing the classic line of
*Silent Service*, *Silent Hunter*, *688(I)*, *Dangerous Waters*,
*Red Storm Rising* / *Cold Waters* and *Wolfpack*. You begin as captain of
USS Nautilus (SSN-571) in 1954; the player may serve the US Navy or the
Soviet Navy in an alternate Cold War that turns hot, 1954–1962.
Walkable boat, every station operable in first person, dynamic campaign,
global ocean with time compression for thousand-kilometre voyages.

**Status: skeleton / pre-production, UNVERIFIED in the editor.** This tree
is design docs, a `.uproject`, C++ boilerplate classes, data tables and
pipeline notes. Nothing here has compiled, opened in the editor, or run
yet. Your first job is M0 verification (below), not new features.

## Layout

- `Docs/` — the design. Start with `00-Vision.md`, then `12-Roadmap.md`
  (milestones M0–M4, gated on desktop verification) and `13-Setup-Guide.md`.
  `09-Tech-Stack.md` holds the ranked engine/plugin decisions.
- `ColdWarSubSim/` — the UE project. `.uproject` (EngineAssociation 5.8,
  Water + PythonScriptPlugin enabled), `Config/`, `Source/ColdWarSubSim/`
  (module + 49 boilerplate classes: Core, Geo, Time, Submarine, Stations,
  Weapons, AI, Campaign, UI, Audio), `Content/` (see below).
- `ColdWarSubSim/Content/` — **README stubs only.** There are no `.umap`,
  `.uasset`, `.fbx` or `.blend` files yet. Each README names the assets
  that belong in its folder and the C++ class they hang off. Create real
  assets through the editor, never by hand-writing binary files.
- `ColdWarSubSim/Content/Data/` — CSV data tables (submarines, torpedoes,
  naval bases, aircraft, surface ships, coastal batteries, missions).
  Keep data here, not hard-coded. Every row carries a Source/Notes column.
- `Blender/` — Nautilus re-export pipeline from the 2015 `.blend` files.
- `Tools/` — geo-data pipeline stubs, headless Editor Python generator
  (`Tools/EditorPython/GenerateProject.py`), Unreal MCP notes.
- `Tests/` — automation test plan (geodetic round-trip, dead reckoning,
  ballast, TDC, detection model). No test code exists yet.
- `MIGRATION.md` — what the 2015 legacy tree was and how it was archived.

## Do not touch

- **Legacy folders** — `Reference Material/`, `Possible Assets/`,
  `Models Rigs Animations/`, `.blend Files/`, `UI Design/`, `UV Unwraps/`,
  `gameMain/`, `Misc or Not Yet Sorted/`. They are 2015 reference material
  (~2 GB) still sitting on `master` because the push tool cannot delete
  files. Do not edit, move, or delete them. The actual gut is Derek's
  desktop step (orphan branch + force push, commands in `MIGRATION.md`).
  The originals are safe on branch `archive/2015-legacy` (commit `2e5cfcd`).
- **`archive/2015-legacy`** — never push to it, never rebase it.
- **`LICENSE`** — MIT (Derek's choice, Nov 2026). Do not revert it to the
  old GPLv2. Third-party BlendSwap assets in the legacy folders carry
  their own licences — see `Docs/10-Data-Sources.md`.
- **Do not buy plugins.** Oceanology (~$189), NWH DWP2 (~$28) and any
  other Fab purchase needs Derek's approval first; verify a 5.8 build
  exists before recommending one. Cesium for Unreal is free.
- **Do not commit** raw GIS data, `.umap`/`.uasset` binaries you did not
  create in the editor, build output (`Binaries/`, `Intermediate/`,
  `Saved/`, `DerivedDataCache/` — all git-ignored), or credentials.

## First tasks (M0 verification, in order)

1. Clone the repo. Confirm `git log` shows `ef524eb8` (skeleton, Nov 25)
   plus this AGENTS.md/Target.cs commit on top.
2. Install UE 5.8 (record the exact minor version, e.g. 5.8.3, in
   `Docs/13-Setup-Guide.md`) and Blender 4.x LTS.
3. Right-click `ColdWarSubSim/ColdWarSubSim.uproject` → Generate Visual
   Studio project files (Windows) or the platform equivalent. This is
   the step the missing `*.Target.cs` files used to block — they now exist.
4. Compile the `ColdWarSubSimEditor` target. Fix whatever fails; every
   `.h`/`.cpp` is marked with its TODOs. Do not claim "compiles" until
   the editor target builds clean.
5. Double-click the `.uproject`. Record every first-open warning
   (known: `DefaultEngine.ini` points at `/Game/Maps/GrotonHarbour`,
   which does not exist yet) and fix or file each one before M1.
6. Run the checks in `Tests/` as they are implemented. Record results
   in `Docs/12-Roadmap.md` by ticking the M0 boxes only when verified.
7. Commit early and small, one concern per commit, on a branch — never
   straight to `master` with unverified code. Derek merges when he says so.

## Design decisions (do not relitigate without asking Derek)

- **World scale:** authoritative position is geodetic `double`
  lat/long/depth; the rendered world is a local ENU frame near the
  player with origin rebasing. Never model the whole planet as one
  World Partition level. See `Docs/03-World-Ocean.md`.
- **Ocean:** Oceanology (primary) + NWH DWP2 (hydrodynamics) + Fluid Flux
  only for harbour shallows. Built-in Water plugin is for the first
  vertical slice only. See `Docs/09-Tech-Stack.md`.
- **Time:** custom campaign clock + transit/dead-reckoning mode at
  32x–4096x. `SetGlobalTimeDilation` only for 0.25x–4x. See
  `Docs/06-Time-Compression.md`.
- **Coastline/bathymetry:** Natural Earth (public domain) + GEBCO
  (CC BY 4.0). OSM only for harbour reference until its ODbL implications
  are cleared. Raw GIS data stays out of the repo.
- **Era discipline:** 1954–1962. Nautilus has 6 bow tubes, no deck gun,
  no stern tubes. Mk 48 (1972), Tartus (1971), Tu-142 (1968) are out of
  era. Anachronism traps are listed in `Docs/04-Ships-Submarines.md`.
- **Donation claim:** do NOT assert SubSim/Neal Stevens donated to this
  project. Checked Nov 2026 across both SubSim threads — not found.
  Documented SubSim funding is Wolfpack and Projekt Messerwetzer only.
  See `Docs/11-History-Legacy.md`.

## Conventions

- C++ boilerplate style: purpose comment on every class, `UPROPERTY`
  for tunables, stub bodies returning safe defaults with a `UE_LOG`
  TODO note. Keep that style when filling stubs in.
- Docs first for design changes: if a change alters a decision in
  `Docs/`, update the doc in the same commit.
- Never present a plan, a file listing, or a successful tool call as a
  verified build. Verification means: built in the editor, on Derek's
  desktop, with the version recorded.
