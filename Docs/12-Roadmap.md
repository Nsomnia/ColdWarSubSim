# 12 — Roadmap

Milestones are sequential and gated: a milestone is done when its
checklist is verified on Derek's desktop (build + run), not when its
files are written. The VM used to author this skeleton has no UE5, no
Qt-style build here, and no way to compile or test — every code file
is marked accordingly.

## M0 — Skeleton (this tree) — PARTIALLY VERIFIED (Linux headless UE 5.9.0, GUI editor pending)

- [x] Legacy archived on `archive/2015-legacy`
- [x] Docs 00–13 + Glossary
- [x] `.uproject` (UE 5.9), Config, C++ boilerplate classes, data tables
- [x] Blender pipeline + Nautilus re-export checklist
- [x] Tools: geo pipeline, Editor Python generator, MCP notes
- [x] Skeleton pushed to `master` 2026-11-25 (`ef524eb8`, 250 files)
- [ ] Later-files search concluded (Bitbucket / SVN / Perforce /
      private repo) — Derek examining ModDB downloads himself (Dec 2026);
      any recovered files go on a second archive branch
- [x] Desktop: orphan-cleanup of `master` per `MIGRATION.md` (done 2026-12-23, clean history from `41b5a47`)
- [x] Linux headless verification: `ColdWarSubSimEditor` target builds clean and loads via `-run=pythonscript -nullrhi` on UE 5.9.0 (2026-12-23)
- [ ] Desktop: open `.uproject` in UE 5.9 GUI editor, confirm it loads, record
      the exact engine version and first-open warnings in `Docs/13-Setup-Guide.md`

## M1 — Harbour vertical slice

- [ ] Verify `m1/title-screen` on the Linux host: build, run
      `Tools/EditorPython/GenerateProject.py` (folders, DataTables, stub
      Blueprints, map shells) and confirm the procedural main menu
      (`AMainMenuHUD`) appears on Play — written, not yet built or run
- [ ] UE 5.9 + Oceanology + NWH DWP2 installed and verified (spike:
      Cesium origin shifting vs Oceanology vs Chaos)
- [ ] Groton theatre level: pen, docks, coastline from Natural Earth,
      bathymetry from GEBCO, harbour detail from OSM (reference only)
- [ ] Nautilus exterior re-exported from the 2015 `.blend` (see
      `Blender/Nautilus/EXPORT-CHECKLIST.md`), floating on Oceanology
      water, surfaced handling
- [ ] Walkable control room + attack centre (one compartment, greybox)
- [ ] Helm + dive stations operable; dive, surface, depth-keeping
- [ ] Built-in Water plugin replaced by Oceanology for this scene
- [ ] Exit criteria: leave Groton surfaced, dive to periscope depth,
      return to pen — at 1x, no crashes, no placeholder art claimed
      as final

## M2 — Transit

- [ ] Geodetic positioning + ENU frame + origin rebasing working
      across a 500 km leg
- [ ] Campaign clock + transit mode (32x–4096x) with dead reckoning
      and event checks
- [ ] Coastline distance-field foam/shallow colour; bathymetry
      depth-under-keel queries
- [ ] Sonar contact generation + passive detection at transit scale
- [ ] Exit criteria: Groton → GIUK gap transit at 1024x with two
      scripted events, arriving with a correct position

## M3 — Combat

- [ ] TDC + periscope attack loop vs a Whiskey-class AI boat
- [ ] Torpedo actors (Mk 14/16), tube loading/reload, dud/circle-runner
      failure model
- [ ] AI: submarine attack/evasion, escort search/attack, MPA barrier
      patrol (P-2 Neptune), coastal battery (Sopka, 1958)
- [ ] Damage, flooding, emergency blow, damage control
- [ ] Exit criteria: a playable convoy attack and a playable
      evasion, both winnable and losable

## M4 — Campaign

- [ ] Campaign manager: patrols, port time, upgrade points, crew
      promotions/medals, logistics
- [ ] US campaign (GUPPY prologue → Nautilus) and Soviet campaign
      (Whiskey → November)
- [ ] Date-gated tech unlocks; captain's log + diary; HQ traffic
- [ ] Difficulty toggles Landlubber → Subnut, independently set
- [ ] Exit criteria: a full 1954–1955 campaign year playable
      start to finish

## After M4

Multiplayer (Wolfpack-style co-op stations) is a post-launch
investigation, not a roadmap milestone. So is a runtime scripting
language for mods (see `Docs/08-Modding.md`).
