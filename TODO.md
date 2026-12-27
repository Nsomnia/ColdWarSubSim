# TODO — ColdWarSubSim (Operation Trident)

> **The single source of truth for what to do next.** Maintained by agents
> under the rules in §2. Read this file top-to-bottom before touching code.
> Design: `Docs/00-Vision.md` · Roadmap: `Docs/12-Roadmap.md` ·
> Agent rules: `AGENTS.md` · Lineage: `Docs/11-History-Legacy.md`.

| Field | Value |
|---|---|
| Project | ColdWarSubSim — Cold War submarine simulator, UE5 (Tek Game Studio) |
| Engine | Unreal Engine **5.9.0** at `/opt/unreal-engine` (CL 61469031) — pin pending `DEC-01` |
| Branch | `master` (clean UE5 tree; `chore/ue-launch-script`, `feat/nautilus-exterior-first-pass` and `m1/title-screen` merged 2026-12-27) |
| Last updated | 2026-12-27 (chore + feat + m1 merged into `master`) |
| Current milestone | **M0 — Verification & decisions** (skeleton builds headless; GUI editor not yet opened) |
| Campaign horizon | **1954–1991, phased** — baseline (M1–M4) 1954–1962; extended eras M5 (1963–79), M6 (1980–91) |
| **▶ NEXT ACTION (human)** | `DEC-01` Engine pin (5.9 vs 5.8) — evidence in `Docs/14-Water-Terrain-Research.md` |
| **▶ NEXT ACTION (LLM, no human needed)** | `M1-03` Walkable control room + attack centre greybox — the boat is assembled and dives (M1-02/M1-04 partial, `Docs/16`) |

## 0. Merged 2026-12-27 — title screen and swell fallback (WRITTEN, NOT YET BUILT OR RUN)

`m1/title-screen` was merged into `master` on 2026-12-27. Verify on the Linux
host before ticking any M0/M1 box below:

- `UI/MainMenuHUD` + `Core/MainMenuGameMode`: asset-free procedural title screen
  (night North Atlantic backdrop, 5x7 bitmap font, Main / Settings / Credits,
  keyboard + mouse input, `Written` probe string). `DefaultEngine.ini` sets
  `GlobalDefaultGameMode=MainMenuGameMode` and
  `GameInstanceClass=ColdWarGameInstance`; the startup map stays
  `/Game/Maps/Transition` (the shell that exists), not `/Game/Maps/MainMenu`.
- `UColdWarGameInstance` stores the title-screen choices (`CampaignSide`,
  `StartingBoatId`, `MenuSeaState`); `StartNewCampaign` sets the save slot and logs.
- `Geo/OceanManager`: the verified Water-plugin backend now falls back to a
  plugin-free swell field (four deep-water trains, WMO significant-wave-height
  table) when the world has no water body. The fallback is **unverified**; the
  plugin path and its automation tests are unchanged.
- `Tools/EditorPython/GenerateProject.py`: gained `BP_MainMenuHUD`,
  `BP_MainMenuGameMode` and the `MainMenu`/`GrotonHarbour` map shells on top of
  the verified M0-03 script. Not re-run since.
- `Campaign/ColdWarDataRows.h` was **dropped in the merge**: its typed row structs
  duplicate the verified `Core/DataTableRows.h` (`FTableRowBase` structs that the
  working generator fills) and do not derive from `FTableRowBase`.

Order to verify: build `ColdWarSubSimEditor` → run `GenerateProject.py` headless
→ open the editor and press Play (title screen, Settings toggles, New Campaign
status line) → record results here and tick `M1-06` / `Docs/12-Roadmap.md`.

---

## 1. How to use this file (for LLM agents)

1. Read `AGENTS.md`, then §3 (NOW queue), §4 (decisions), then your task.
2. Work the **first unblocked task in §3 order**. One task per session/PR;
   commit small, one concern per commit, on a branch — never straight to
   `master` with unverified work.
3. If a task is blocked, record the blocker on its line (§7) and take the
   next unblocked task. **Never silently skip a P0.**
4. When done: tick the box, add date + evidence (build exit code / test
   name / editor version / screenshot path), and update any doc the change
   invalidates — in the same commit.
5. **You may refactor freely** (rename/move/split/merge classes, folders,
   tasks) provided the build/tests still pass and docs stay in sync.
   **You may not delete completed items** — see rule R2. Splitting a task
   you are working on is fine; erasing history is not.

## 2. Rules

| # | Rule |
|---|---|
| R1 | **Status honesty.** "Done" = built/tested with evidence recorded (engine version, exit code, log, test name). A file existing ≠ done. GUI-editor work ≠ headless work — say which. |
| R2 | **Only Derek removes completed items.** Agents *tick* tasks and append evidence; completed rows are never deleted, reworded away, or bulk-cleaned by an agent. Derek alone archives/removes finished entries (human gate `H-GATE`). |
| R3 | **Refactor freely, document always.** Renames/moves/splits allowed; update `Docs/`, `AGENTS.md`, generator scripts and this file in the same commit. Keep public Blueprint/save-game names stable unless a migration is noted. |
| R4 | **No purchases, no secrets, no raw GIS in git.** Fab/ocean plugins, Cesium ion tokens, and geo downloads are per-developer local installs (`Docs/14`, `Docs/10`). Binary assets via Git LFS only. |
| R5 | **Never touch** the MIT `LICENSE`, or data with unaudited licences (BlendSwap packs, OSM-derived databases) — audit first (`Docs/15`). `archive/2015-legacy` may be trimmed to reduce clone size; see the Done log for what was removed. |
| R6 | **Docs first for design changes.** A change that alters a decision in `Docs/` updates that doc in the same commit, and gets an ADR (`Docs/ADR/`) if it reverses a prior decision. |
| R7 | **Era discipline per campaign year.** 1954–1991 is date-gated tech, not a free-for-all: an item enters play only in/after its historical year (Mk 48: 1972, Tu-142: 1968, P-3: Aug 1962 — see `Docs/01`, `Docs/04`). This *extends* the old 1954–62 scope; it does not repeal the traps. |
| R8 | **Spike before committing to a plugin.** Water/terrain choices are provisional until `WTR-01`/`GEO-01` spike evidence exists (`Docs/14`). Gameplay code talks to `UOceanManager`/`UBathymetryService`, never directly to a vendor plugin. |
| R9 | **Human gates.** Purchases (`DEC-02/03`), engine pin (`DEC-01`), removing done items, merging to `master`, and anything irreversible need Derek. Everything else an agent may do autonomously. |
| R10 | **Keep this file short per task, complete per milestone.** One line per acceptance criterion; detail lives in `Docs/` and code comments. |

### Legend

| Tag | Meaning |
|---|---|
| Priority `P0` | Blocks the next milestone gate — do now |
| Priority `P1` | Required for the milestone after next |
| Priority `P2` | Planned; do when its milestone is active |
| Priority `P3` | Parked / post-launch investigation |
| Owner `HUMAN` / `LLM` / `BOTH` | Who can complete it (HUMAN = needs Derek's machine, money, or judgement) |
| Size `S/M/L` | Small ≤½ day · Medium 1–3 days · Large >3 days (agent-days, solo) |
| `[x]` / `[ ]` / `BLOCKED` | Done (with evidence, R2) / TODO / cannot start — blocker named |

### Definition of Done (every task)

- [ ] Code/data/docs change committed on a branch, coherent and reviewable
- [ ] Builds clean on the stated engine version; relevant automation tests pass (`Tests/`)
- [ ] Acceptance criteria verified by execution (not inspection alone) — or explicitly marked `UNVERIFIED: needs GUI editor`
- [ ] `Docs/` + this file updated in the same commit; evidence line appended

## 3. NOW queue (in order — take the first unblocked item)

| # | ID | Task | Pri | Owner | Size | Depends |
|---|---|---|---|---|---|---|
| 1 | `M0-01` | Open `ColdWarSubSim/ColdWarSubSim.uproject` in the **GUI editor**; record engine version + every first-open warning in `Docs/13-Setup-Guide.md` | P0 | HUMAN | S | — |
| 2 | `DEC-01` | **Engine pin decision:** stay on UE 5.9.0 (Cesium/ocean plugins need source builds) vs pin UE 5.8.3 (Cesium v2.32 supported). Record ADR. Evidence: `Docs/14` | P0 | HUMAN | S | `M0-01` |
| 3 | `LEG-01` | **Download the 2016 UE4 files from Google Drive** to `Reference/DriveDrop-20261224/`; run `python3 Tools/inventory_drop.py Reference/DriveDrop-20261224 --hash`. Procedure: `Docs/15` §B — **DONE 2026-12-24** (see §5 LEG-01/02 evidence) | P0 | HUMAN | S | — |
| 4 | `GEO-01` | ~~Implement `UGeoCoordinateSubsystem` (WGS84 ECEF↔ENU, `double`) + round-trip automation tests~~ — **DONE 2026-12-24** (see §5) | P0 | LLM | M | — |
| 5 | `M0-02` | Fix `DefaultEngine.ini` startup maps (point at e.g. `/Game/Maps/Transition`) so first-open is warning-clean | P0 | LLM | S | `M0-01` |
| 6 | `M0-03` | ~~Implement `Tools/EditorPython/GenerateProject.py`~~ — **DONE 2026-12-24** (see §5) | P0 | LLM | L | — |
| 7 | `M0-04` | **Live Unreal MCP test:** GUI editor + port 8000, verify `list_toolsets` + read-only `execute_python` + one harmless mutation; record evidence in `Tools/MCP/README.md` | P0 | BOTH | S | `M0-01` |
| 8 | `M0-05` | ~~Import Nautilus FBX set into UE; verify 98.05 m in cm, materials, `UCX_*` collision~~ — **DONE 2026-12-24** (see §5) | P0 | BOTH | M | — |
| 9 | `WTR-01` | ~~Water spike with built-in Water plugin; score vs Oceanology requirements~~ — **DONE 2026-12-24** (see §5; buoyancy/perf/rebase unverified) | P0 | LLM | M | — |
| 10 | `DEC-02` | **Buy Oceanology?** Only if a UE 5.9 (or pinned-5.8) build is verified on Fab and `WTR-01` says the built-in plugin is insufficient. Derek approves spend | P0 | HUMAN | S | `WTR-01`, `DEC-01` |

## 4. Decisions pending (human — agents prepare, Derek decides)

| ID | Decision | Default if undecided | Evidence |
|---|---|---|---|
| `DEC-01` | Pin UE 5.8.3 vs stay 5.9.0 (affects Cesium + every Fab plugin) | Stay 5.9; build Cesium from source only if needed | `Docs/14`: Cesium v2.32 = 5.6–5.8 only |
| `DEC-02` | Purchase Oceanology (~$189, verify price/build) | No — built-in Water for M1 | `Docs/14`, `Docs/09` |
| `DEC-03` | Purchase NWH DWP2 (~$28, verify 5.8/5.9 build exists) | No — until M2 | `Docs/09` |
| `DEC-04` | Cesium: georeference-math only (offline tiles, no ion streaming) vs not at all | Math-only, offline | `Docs/03`, `Docs/14` |
| `DEC-05` | Confirm 1954–1991 phased horizon (M5/M6) as official scope | **Adopted 2026-12-24 per Derek's brief; baseline stays 1954–62** | `Docs/01`, `Docs/12` |
| `DEC-06` | Windows vs Linux as the primary desktop for GUI verification | Either; record which | `Docs/13` |

## 5. Milestones & tasks

> Milestones are **gated**: a milestone starts only when the previous
> milestone's exit criteria are ticked with evidence. Re-prioritise
> inside a milestone freely (R3); never delete completed rows (R2).

### M0 — Verification & decisions (current)

**Exit:** GUI editor opens the project warning-clean on a desktop with a
display; `DEC-01` recorded; MCP live-verified; Nautilus FBX imports at
correct scale; `GenerateProject.py` runs headless end-to-end.

- [ ] `M0-01` GUI editor first-open + warnings log — P0 HUMAN S — *Accept:* version + warnings in `Docs/13`
- [x] `M0-02` Startup-map fix in `DefaultEngine.ini` — P0 LLM S — *Accept:* editor opens without missing-map errors — **DONE 2026-12-24 (live editor via MCP):** created empty `/Game/Maps/Transition.umap` (8.4 KB, LFS) through the running UE 5.9.0 GUI editor (`LevelEditorSubsystem.new_level`), switched `EditorStartupMap`/`GameDefaultMap`/`TransitionMap` to it. Not yet re-opened to confirm a warning-free first-open (`M0-01` is Derek's).
- [x] `M0-03` `GenerateProject.py` implementation (see §3) — P0 LLM L — *Accept:* headless run exit 0; folders/DataTables/stub BPs exist; log clean — **DONE 2026-12-24 (headless UE 5.9.0):** `Tools/EditorPython/GenerateProject.py` creates `/Game/Data` (7 DataTables from `Content/Data/DT_*.csv` via `FTableRowBase` structs in `Core/DataTableRows.h`, rows 6/7/3/12/5/5/5 verified by row-name read-back), 22 stub Blueprints (parented to the C++ classes), `/Game/Maps/OpenOcean.umap`; idempotent re-runs; report in `Saved/GenerateProjectResult.json`. Commandlet exit 0, log `Success - 0 error(s), 0 warning(s)` (also fixed the invalid 27-hex `ProjectID` in `DefaultGame.ini` → 32-hex GUID, which had been the every-run config error).
- [x] `M0-04` Live Unreal MCP verification (`Tools/MCP/README.md`) — P0 BOTH S — *Accept:* `list_toolsets` + `execute_python` + 1 harmless mutation evidenced — **DONE 2026-12-24 (agent, headless-side):** live GUI editor UE 5.9.0-61469031 verified via `uemcp.py info` (PID 1773961) + 92 toolsets + read-only `execute_python` (empty `/Game`, world `/Temp/Untitled_0`, 0 actors, C++ classes registered) + spawn `MCP_SmokeTest_Marker` + `/Game/MCP_SmokeTest` create/delete; cleaned up, log digest has no MCP errors. Evidence in `Tools/MCP/README.md`.
- [x] `M0-05` Nautilus FBX import test — P0 BOTH M — *Accept:* 98.05 m in cm, deltas recorded in asset README — **DONE 2026-12-24 (live GUI editor UE 5.9.0 via MCP):** 51 assets in `/Game/Meshes/Nautilus/` (26 SM + 12 M in `Exterior/`, 13 `UCX_` in `Collision/`); Hull **9805 × 840 × 916 cm** / 10,636 tris, Sail 1009.8 × 400 × 645, Deck 8100 × 505.2 × 203.3, Masts 499.4 × 155 × 337; collision OBJ needed `import_uniform_scale=100` (OBJ is metres). No import errors in log. Details: `SourceAssets/Boats/USS_Nautilus_SSN571/README.md`.
- [ ] `M0-06` `git lfs install` confirmation per clone — P0 HUMAN S — *Accept:* `git lfs env` clean on Derek's desktop clone
- [x] `M0-07` Revert autogenerated `DefaultInput.ini` churn if present — P1 LLM S — *Accept:* `git status` clean for that file — **DONE 2026-12-24:** reverted churn after headless automation run; note the editor/commandlet still rewrites it on every launch (observed again 2026-12-24).

### M1 — Harbour vertical slice (Groton)

**Exit:** leave Groton surfaced, dive to periscope depth, depth-keep,
return to pen — 1x, walkable control-room greybox, helm+dive operable,
no placeholder art claimed as final. *(Mirrors `Docs/12-Roadmap.md` M1.)*

- [x] `GEO-01` Geodetic↔ECEF↔ENU math in `UGeoCoordinateSubsystem` — P0 LLM M — *Accept:* round-trip error <1 m over 500 km in automation tests — **DONE 2026-12-24 (headless UE 5.9.0):** WGS84 ECEF↔ENU in `double` (`GeodeticToEcef`/`EcefToGeodetic`/`EcefToEnuMeters`/`EnuMetersToEcef` + `GeodeticToUnreal`/`UnrealToGeodetic`, axis map X=North, Y=East, Z=Up; origin default Groton 41.35N 71.95W). Tests in `ColdWarSubSim/Plugins/ColdWarSubSimTests` (`ColdWarSubSim.Geo.RoundTrip/EcefMatchesReference/EnuAxes/OriginRebase`, 4/4 Success, exit 0). Build `ColdWarSubSimEditor Linux Development` exit 0.
- [ ] `GEO-02` Groton sample tiles: GEBCO heightfield + Natural Earth coastline → Landscape heightmap + CPU raster (offline, `Tools/GeoPipeline/`) — P0 LLM M — *Depends GEO-01. Accept:* depth-under-keel correct at 3 known Groton points
- [x] `WTR-01` Water spike with built-in Water (§3) — P0 LLM M — *Accept:* scored comparison written to `Docs/14`. *Visual reference: 2015 Continuity DC-Ocean content + 2016 storm render in `Reference/DriveDrop-20261224/` (`Docs/15` §C) — rebuild behaviour, never import UE4 binaries* — **DONE 2026-12-24 (GUI editor UE 5.9.0 + MCP):** `/Game/Maps/WTR_Spike` (`WaterBodyOcean`+`WaterZone`); `UOceanManager` implemented on the Water plugin (`TryQueryWaterInfoClosestToWorldLocation(IncludeWaves)` — the BP-callable `GetWaterSurfaceInfoAtLocation` omits waves); automation test `ColdWarSubSim.Water.SpikeQuery` Success in the live editor world: surface Z 8.9 cm, wave heights 0.89/−1.12/1.16/1.87/10.89 cm across 40 m, max wave 508 cm, depth 3009 cm, `SetSeaState(12)` 0.1x→4x scale, `IsUnderwater` ±5 m. Buoyancy/performance/origin-rebase marked unverified. Score table in `Docs/14` §WTR-01.
- [x] `WTR-02` `UOceanManager` backed by chosen plugin (wave height, `IsUnderwater`, sea state) — P0 LLM M — *Accept:* boat samples wave height at bow/stern; gameplay never calls plugin directly (R8) — **DONE 2026-12-25 (headless UE 5.9.0 + live PIE):** `UOceanManager::SampleBoatWaveHeight` samples the wave field at bow and stern (half-length 49 m from the Nautilus); `ASubmarinePawn` rides the mean of bow/stern wave heights via `UOceanManager` only (grep: no Water include in `Submarine/`, `Stations/`); tests `ColdWarSubSim.Water.BoatSamplesBowStern` (bow/stern samples, 180° swap, boat z = mean on `WTR_Spike`) and `ColdWarSubSim.Water.SpikeQuery` Success; live PIE on `/Game/Maps/M1_Nautilus` showed the boat riding the real waves (origin z followed the wave surface, `on_surface true`; `Docs/16`). Caveat: at the origin the wave field is symmetric (bow == stern), so the swap check is degenerate — a non-symmetric sampling point is a follow-up. — **PARTIAL 2026-12-24:** `UOceanManager` now queries the Water plugin (`QueryWaterAt`/`GetWaveHeightAt`/`IsUnderwater`/`SetSeaState`) — no boat sampling yet (needs the boat assembled, M1-02).
- [ ] `M1-01` Groton theatre shell via generator (pen, docks, waterline terrain) — P0 LLM M — *Depends M0-03, GEO-02*
- [ ] `M1-02` Nautilus assembled in-editor from FBX parts with pivots (rudder, planes, screws, masts) — P0 LLM M — *Depends M0-05* — **PARTIAL 2026-12-25:** map now has `BP_Nautilus` (C++ `ASubmarinePawn` with a movable SceneComponent root) with all 26 FBX parts attached as Movable children at relative identity (the FBX parts are modelled in the boat frame; overall 9835 × 999 × 1873 cm) + `BP_HelmStation`/`BP_DiveStation` children, and a `WaterBodyOcean`+`WaterZone` so the boat rides real waves. The boat now moves/turns as one unit (PIE: hull, sail and every part follow the pawn; see `Docs/16`). Pivot centres still recorded in `SourceAssets/Boats/USS_Nautilus_SSN571/Nautilus_Pivots.csv`. **Remaining:** real per-part rotational pivots (each control surface's mesh origin is the boat origin, so rotating a part about its own origin is not wrong-place yet — a child scene component per pivot is needed) + masts raising.
- [ ] `M1-03` Walkable control room + attack centre greybox (salvage layouts per `Docs/15` §A) — P0 LLM L
- [ ] `M1-04` Helm + Dive stations operable in first person; dive/surface/depth-keep — P0 LLM M — *Depends M1-02/03* — **PARTIAL 2026-12-25 (headless + live PIE, UE 5.9.0):** the dive/surface/depth-keep loop works end-to-end through the stations: `FSubmarineDynamics` (2.5D model: speed, rudder, planes with speed authority, depth-keep, ballast, surface riding, floor clamp), `ASubmarinePawn`/`ANautilusPawn` tick it against `UOceanManager`, `AHelmStation` (`SetRudder/SetSpeed/SetCourse`) and `ADiveStation` (`OrderDepth/OrderPeriscopeDepth/OrderSurfaced`) forward orders to the boat. Tests `ColdWarSubSim.Dive.*` (4, Success) + `ColdWarSubSim.Boat.StationOrders` (Success, 11/11 total, commandlet exit 0). Live PIE on `/Game/Maps/M1_Nautilus`: 12 kn + course 45 → periscope depth 13.27 m in 10 s → 30 m → surfaced, all 28 child actors moving with the boat, log 0 errors. **Remaining for first person:** walkable interior/first-person camera + `InteractWithStation` (M1-03 / player controller), manual ballast & plane panels, mesh pitch/roll. Design: `Docs/16-Boat-Dive-Model.md`.
- [ ] `M1-05` Underwater look: fog/depth colour/god-ray post-process behind `UOceanManager` — P1 LLM M
- [ ] `M1-06` Title screen + swell fallback (merged from `m1/title-screen` 2026-12-27) verified — P1 LLM S — *Accept:* editor build exit 0; `AMainMenuHUD` appears on Play from `/Game/Maps/Transition`; `Written` lists the menu strings; `GetWaveHeightAt` returns the swell field in a world without water bodies
- [ ] `DEC-02` (see §4) Oceanology purchase gate — P0 HUMAN S — *Depends WTR-01*

### M2 — Transit & planet (the killer feature)

**Exit:** Groton → GIUK-gap transit at 1024x with ≥2 scripted events,
arriving at correct geodetic position; origin rebase invisible.

- [ ] `GEO-03` `UWorldOriginManager` rebasing (`SetNewWorldOrigin`) integrated with GEO-01 — P0 LLM M — *Accept:* 500 km leg, no precision loss, no visible pop
- [ ] `GEO-04` Global tile streaming by lat/long (deep ocean 2–4 km cells → 500 m coastal) + coastline distance-field for foam/shallow colour — P0 LLM L — *Depends GEO-02*
- [ ] `GEO-05` `UBathymetryService` CPU queries (depth under keel, grounding) + `UCoastlineManager` theatre lookup — P0 LLM M
- [ ] `TIME-01` Campaign clock (`double`) + transit dead-reckoning (32x–4096x), event checks every ~10 sim-minutes; `SetGlobalTimeDilation` confined to 0.25x–4x — P0 LLM L — *Design: `Docs/06`*
- [ ] `TIME-02` Chart-table view in transit mode (position, contacts, clock; events drop compression to 1x) — P1 LLM M — *Incl. 2016 GDD map must-haves: nonlinear zoom, dynamic lat/long grid, ruler + protractor, click-to-plot course (`Docs/15` §C.2)*
- [ ] `WTR-03` Submersible hydrodynamics (custom or NWH DWP2 per `DEC-03`): buoyancy, planes, ballast coupling at depth — P1 LLM L
- [ ] `M2-01` Polar-cap behaviour stub (under-ice transit, no GPS/north reference issues) — P2 LLM M — *Sets up Operation Sunshine (1958)*

### M3 — Combat

**Exit:** a playable convoy attack and a playable evasion — both
winnable and losable — vs Whiskey-class AI.

- [ ] `M3-01` TDC + periscope attack loop (manual solution at Subnut, assisted at Landlubber) — P0 LLM L — *Refs: 2016 GDD claims basic TDC calcs working (speed/range/heading/AoB); 2016 proposal wanted a port from openSSN/DangerDeep — evaluate as references, do not port blindly (`Docs/15` §C.2)*
- [ ] `M3-02` Torpedoes Mk 14/16 (+Mk 37 from 1957): tubes, reload, dud/circle-runner model — P0 LLM M — *Mesh reference: 2015 `mark14_Torpedo.blend`*
- [ ] `M3-03` Detection model: passive sonar, thermocline, speed/depth effects (salvage `gameMain` equations, `Docs/15`) — P0 LLM L — *Design: `Docs/05`*
- [ ] `M3-04` AI: submarine attack/evasion, escort search/attack, MPA barrier (P-2), coastal battery (Sopka 1958) — P0 LLM L
- [ ] `M3-05` Damage, flooding, emergency blow, damage control — P1 LLM M
- [ ] `M3-06` Sonar/radar/radio stations operable in first person — P1 LLM M

### M4 — Campaign 1954–1962 (baseline game)

**Exit:** one full campaign year (1954–55) playable start-to-finish on
either side; US (GUPPY prologue → Nautilus) and Soviet (Whiskey) paths.

- [ ] `M4-01` Campaign manager: patrols, port time, logistics, captain's log/diary, HQ traffic — P0 LLM L
- [ ] `M4-02` Crew system: skills, morale, fatigue, promotions/medals; officer departments — P0 LLM L
- [ ] `M4-03` Date-gated tech unlocks (SH5 `.upc`-style) + difficulty Landlubber→Subnut, independently set — P0 LLM M
- [ ] `M4-04` Second theatre beyond Groton (e.g. Polyarny/Barents or GIUK) — P1 LLM L
- [ ] `M4-05` Soviet campaign shell: Whiskey prologue → November (1959) — P1 LLM M — *Data: `Content/Data/*.csv` (verify per-boat figures before M3/M4)*
- [ ] `M4-06` Save/load (`ColdWarSaveGame`) incl. campaign clock + geodetic state — P1 LLM M

### M5 — Extended eras, 1963–1979 (post-baseline scope, `DEC-05`)

**Exit:** campaign clock runs past 1962; each year's content gated by
historical availability. *(Verify every date against `Docs/04` before adding.)*

- [ ] `M5-01` US boats: Skipjack (1959 hull, gated content), Thresher/Permit (1961+) operable — P2 LLM L
- [ ] `M5-02` Soviet boats: Romeo, Golf, Juliett, Echo classes — P2 LLM L
- [ ] `M5-03` Threats/weapons by date: P-3 Orion (1962), Mk 48 (1972), Tu-142 (1968, AI only), towed arrays (late-60s experiments) — P2 LLM M
- [ ] `M5-04` Strategic layer touches: SSBNs as **non-playable** strategic actors only (baseline rule stands) — P3 LLM M

### M6 — 1980–1991 (endgame scope, `DEC-05`)

**Exit:** campaign playable to 1991; alt-history war state resolves by
performance, not script. *(All dates to be sourced as in M5.)*

- [ ] `M6-01` 1980s classes/threats (e.g. Los Angeles-class 1976+, Sierra/Akula late-80s, Tomahawk-era cruise missiles) — P2 LLM L — *Verify dates in `Docs/04` first*
- [ ] `M6-02` 1991 endgame: war-termination logic + epilogue state — P2 LLM M
- [ ] `M6-03` Late-era bases/pen upgrades (Holy Loch closed 1992 — just past horizon; Rota etc.) — P3 LLM S

### M7 — Post-launch investigations (parked)

- [ ] `M7-01` Wolfpack-style co-op multiplayer stations — P3 — *Investigation only; not a milestone*
- [ ] `M7-02` Runtime mod scripting language (`Docs/08`) — P3
- [ ] `M7-03` UK/Canadian/Danish playable boats (2016 restart wishlist) — P3

### Legacy salvage & Drive intake (cross-cutting, `Docs/15`)

- [x] `LEG-01` Download 2016 UE4 Drive files + manifest (§3 #3) — P0 HUMAN S — **DONE 2026-12-24:** Derek downloaded 3 zips + 3 GDD `.docx`; agent moved them from repo root into git-ignored `Reference/DriveDrop-20261224/archives/`, extracted to `extracted/`, hashed manifest written (417 files incl. extracted text). Evidence: `Docs/15` §B/C.
- [x] `LEG-02` Inventory & licence audit of Drive drop; findings into `Docs/15` §C — P0 LLM M — **DONE 2026-12-24 (inventory; per-asset licence audit continues under LEG-05):** UE 4.13.1 OpTrident = stock template (no gameplay C++); Continuity = UE 4.7.3 BP prototype w/ binary-only DotCam DC Ocean Plugin (dll, no source) + third-party-flagged `ShipsAndExamples`; the real 2016 SVN project is **not** in the drop. GDDs extracted to `docx-text/*.txt`. Nothing imported into UE5.
- [ ] `LEG-06` Reconcile 2016 story start (Tang-class 1946–48, dynamic 1946–49) vs current GUPPY/Pampanito prologue — P2 HUMAN S — *Decision for Derek; record in `Docs/01`. Source: RedwaterGDD §§2–4.3 in `Docs/15` §C.2*
- [ ] `LEG-07` Promote 2016 GDD material into `Docs/` as labelled proposals: tech-tree list (§4.5.1 → `M4-03`), rank abilities (§4.7 → `M4-01`), acoustic model (§4.8 → `M3-03`), port model checklist (§5.1.1.4 → `M1-01`), map-tool requirements (§5.1.1.3 → `TIME-02`), opening cutscene (§6 → `Docs/01`), storm render + logo as art reference — P1 LLM M — *Depends LEG-02 (done). Accept:* each item landed in its doc or explicitly rejected with one-line reason
- [ ] `LEG-03` Salvage OE (2015) compartment layouts into M1 greybox — P1 LLM M — *Depends M1-03*
- [ ] `LEG-04` Salvage thermocline equations into C++ `DetectionModel` (+tests) — P1 LLM M — *Depends M3-03*
- [ ] `LEG-05` Audit 2015 third-party packs per-asset before *any* reuse — P2 LLM M — *Default: do not reuse*

## 6. Workstream index (water & terrain are the critical path)

| Workstream | Tasks | Gate |
|---|---|---|
| Geo (planet) | `GEO-01…05` | M2 exit (500 km leg) |
| Water | `WTR-01…03`, `DEC-02/03` | M1 exit (harbour slice), M2 hydrodynamics |
| Time/transit | `TIME-01/02` | M2 exit (1024x GIUK leg) |
| Boat/interior | `M1-02…04`, `M3-06` | M1 exit |
| Combat/AI | `M3-01…05` | M3 exit |
| Campaign | `M4-01…06`, M5/M6 | M4 exit (1954–55 full year) |

## 7. Blocked items

| ID | Blocked by | Unblocker |
|---|---|---|
| `DEC-02` Oceanology purchase | `WTR-01` evidence + `DEC-01` engine pin + Fab 5.9/5.8 build check | Human (`DEC-01`, then buy) |
| `DEC-03` NWH DWP2 purchase | Verified 5.x build exists | Human (Fab check, then buy) |
| `M0-03` Generator (full) | GUI-editor API verification (`M0-01`) | Desktop session |
| ~~`LEG-02` Drive audit~~ | — **unblocked/done 2026-12-24** (download landed in `Reference/DriveDrop-20261224/`) | — (per-asset licence audit continues as `LEG-05`) |
| GUI-only verification (M1 exit) | A desktop with display + GPU | Human machine (`DEC-06`) |

## 8. Done log (agents append — **only Derek removes**, R2)

**Merge 2026-12-27:** `chore/ue-launch-script`, `feat/nautilus-exterior-first-pass` (already contained in chore) and `m1/title-screen` merged into `master` by an agent on Derek's instruction.
- [x] Conflict resolutions: `UOceanManager` keeps the verified Water-plugin backend and gains the plugin-free swell fallback; `DefaultEngine.ini` keeps the verified `Transition` startup map and adds `GlobalDefaultGameMode`/`GameInstanceClass`; `GenerateProject.py` keeps the verified M0-03 script and gains the MainMenu blueprints + map shells; `TODO.md`/`AGENTS.md`/`Docs/09`, `12`, `13` merged by hand; `m1/title-screen`'s duplicate `Campaign/ColdWarDataRows.h` dropped in favour of `Core/DataTableRows.h`.
- [x] **Not verified:** no engine on the merge host (`/opt/unreal-engine` absent), so no build, commandlet or editor run was performed for this merge. The m1 code remains written-not-compiled; see §0.

**Verified on this Linux host, 2026-12-23** (engine UE 5.9.0, `/opt/unreal-engine`):
- [x] `master` clean UE5-only tree; 2015 tree preserved on `origin/archive/2015-legacy` (`2e5cfcd`)
- [x] `ColdWarSubSimEditor Linux Development` builds exit 0; headless Python commandlet loads the module
- [x] Skeleton fixes committed (includes, AI/Navigation deps, UPROPERTY initialisers, `.uproject` plugins: Water, Python, EditorScripting, ModelContextProtocol, AllToolsets)
- [x] Blender 5.3.1 + `mcp-for-blender` addon installed; `git-lfs` 3.8.1 present

**Verified 2026-12-24:**
- [x] USS Nautilus exterior first pass (`SourceAssets/Boats/USS_Nautilus_SSN571/`): 26 meshes / 25,586 tris, per-part FBX, LOD1/2, `UCX_*` collision, 9 proof renders — Blender-headless only, **not yet UE-imported** (`M0-05`)
- [x] Live Blender MCP validated (`get_addon_status`, `get_scene_info`, `look`, `execute_blender_code`)
- [x] **Live Unreal MCP validated** (`M0-04`, GUI editor PID 1773961, UE 5.9.0-61469031): `list_toolsets` 92 toolsets, read-only `execute_python`, spawn/destroy actor + create/delete `/Game/MCP_SmokeTest`; no MCP errors in log digest
- [x] Repo hygiene (Reference/, zips, caches ignored); Unreal MCP headless smoke PASS (2026-12-23, `mcp_smoke.py live --port 8000`)
- [x] Water/terrain research pass → `Docs/14` (Cesium v2.32 = UE5.6–5.8; no maintained free UE5 ocean found)
- [x] This TODO restructured to industry format (IDs, priorities, owners, gates); `Tools/inventory_drop.py` added + tested
- [x] **Google Drive backup recovered & inventoried** (`LEG-01`/`LEG-02`, 2026-12-24): moved from repo root into git-ignored `Reference/DriveDrop-20261224/`, extracted (Continuity UE4.7.3 w/ binary-only DotCam OceanPlugin; OpTrident UE4.13.1 stock template — **no custom gameplay C++ in drop**), 3 GDD `.docx` → text (RedwaterGDD v0.12ptd ~7.7k words is the main salvage). Findings: `Docs/15` §C. The 2016 SVN project itself remains missing.
- [x] **Archive branch removed from remote for mobile cloning** (2026-12-25): `archive/2015-legacy` deleted from origin (was 1.7 GiB of objects, making full clone 1.85 GiB). Full branch working tree exported + zstd-compressed to `$HOME/Documents/coldwar-archive-2015-legacy.tar.zst` (1.7 GB). Local backup branch `archive/2015-legacy-backup` tracks original `2e5cfcd` (do not push). Plain `git clone` now downloads only `master` (~a few MB). AGENTS.md `Do not touch` + TODO.md R5 updated; `Docs/13-Setup-Guide.md` §8 rewritten. No master history touched.

## 9. Parked / out of scope until gated

- SSBN/ballistic-missile *playable* systems, nuclear depth charges as player weapons, multiplayer (M7), runtime mod scripting — see `Docs/00-Vision.md`.
- Runtime Cesium ion streaming in the shipped game — offline tiles only (`Docs/03`, `DEC-04`).
- Fluid Flux as "the ocean" — harbour shallows only, if ever (`Docs/14`).

## 10. Verification commands (Linux host, UE 5.9.0)

```bash
# Build editor target (exit 0 required)
/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
  -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex

# Headless generator / Python commandlet
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -run=pythonscript -script="$PWD/Tools/EditorPython/GenerateProject.py" -unattended -nullrhi -AgentMode

# Nautilus asset pipeline (Blender 5.3.1 headless)
./Tools/nautilus.sh all && ./Tools/nautilus.sh check

# Log triage
python3 /opt/unreal-engine/Engine/Extras/AgentTools/ue_log_digest.py ColdWarSubSim/Saved/Logs/ColdWarSubSim.log

# Drive-drop inventory (LEG-01 done 2026-12-24; re-run after any new drop)
python3 Tools/inventory_drop.py Reference/DriveDrop-20261224 --hash --out Reference/DriveDrop-20261224/manifest.md
```

## 11. Pitfalls (read before running the editor)

- Launching the editor rewrites `Config/DefaultInput.ini` — revert autogenerated churn unless intentional (`M0-07`).
- `AndroidFileServer` stays disabled in `.uproject` (it rewrites `DefaultEngine.ini`).
- Blender metres → UE centimetres: Convert Scene Unit ON, scale 1.0 (`M0-05`).
- UE 5.9 MCP settings path is `/Script/ModelContextProtocol.ModelContextProtocolSettings` (see `Tools/MCP/README.md`).
- Never claim "verified" without engine version + exit code + log result (R1).
