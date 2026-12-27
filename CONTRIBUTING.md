# Contributing to ColdWarSubSim

## Ground rules

1. **This is a skeleton.** Nothing here is verified in the editor yet.
   If you build or test something, record the UE version, the steps and
   the result in the file's header comment or in `Docs/12-Roadmap.md`.
2. **No binaries in the repo.** No `.uasset`, `.umap`, `.fbx`, `.blend`,
   `.psd`, `.zip` or GIS data. Generated/editor artefacts live in your
   local `ColdWarSubSim/` project folder, which is git-ignored
   (`Saved/`, `Intermediate/`, `Binaries/`, `DerivedDataCache/`).
3. **No purchased assets.** Oceanology, NWH DWP2, Fluid Flux and any
   Fab content are bought per-developer and installed locally; never
   commit them. The same applies to Cesium ion tokens — keep them in
   local config, never in a committed file.
4. **No raw GIS data.** Coastline/bathymetry sources are documented in
   `Docs/10-Data-Sources.md`; only small processed tiles may be
   committed, and only after a licence check.
5. **Facts need sources.** Ship data, dates, base locations and weapon
   specs go in `ColdWarSubSim/Content/Data/*.csv` with a `Source` column.
   If a figure is approximate or source-dependent, say so in `Notes` —
   do not silently pick the flattering number. Known traps are listed in
   `Docs/04-Ships-Submarines.md`.
6. **Design proposals are labelled as proposals.** Anything marked
   "design proposal" in the docs is a decision to be made, not a fact.

## How to work

- Pick the first unblocked task in `TODO.md` §3 (IDs like `GEO-01`,
  `WTR-01`) — that file owns sequencing, priorities and evidence rules.
- **Agents tick completed tasks; only Derek (project lead) removes
  completed entries** from `TODO.md` (rule R2). Refactoring/moving open
  work is fine if docs stay in sync (R3).
- Pick a milestone in `Docs/12-Roadmap.md` and a file or folder to own.
- C++ first, Blueprints second: gameplay logic belongs in the C++
  classes under `Source/ColdWarSubSim/`; Blueprints wire presentation,
  animation and level content on top of them.
- Keep the Python generators in `Tools/` as the source of truth for
  repeatable layout and data work; if you change the project layout by
  hand, update the generator too.
- One focused commit per change, with a message that names the area
  (`Docs:`, `Source/Geo:`, `Data:` …) and the milestone (M0–M4).

## Communication

- Design discussion: the SubSim thread
  https://www.subsim.com/radioroom/showthread.php?t=218165
- Project lead: Derek Vanee (Nsomnia), Tek Game Studio.
- Be kind, be specific, and cite your sources — this project runs on
  volunteer enthusiasm and naval history nerds.
