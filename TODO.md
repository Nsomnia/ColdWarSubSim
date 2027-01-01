# TODO — ColdWarSubSim (Operation Trident)

> **Single source of truth for sequencing; optimised for an LLM agent.**
> Read `AGENTS.md` + `TODO.md` §1–§3, then `Docs/Agent/WORKFLOW.md`.
> Sequenced queue: §3 → §5 (milestones). Rules: §2. Design: `Docs/`.
> When a task is ready for Derek to playtest, add a `.review/<ID>-name.md` card (R11).

| Field | Value |
|---|---|
| Project | ColdWarSubSim — Cold War submarine simulator, UE5 (Tek Game Studio) |
| Engine | Unreal Engine **5.9.0** at `/opt/unreal-engine` (CL 61469031) — pin pending `DEC-01` |
| Host / tools | Linux, Blender 5.3.1, Git LFS 3.8.1, `rtk` 1.4.0, UE MCP :8000, Blender MCP :9876 |
| Last updated | 2027-01-01 (branch merge + agentic harness restructure) |
| Campaign horizon | **1954–1991, phased** — baseline (M1–M4) 1954–1962; extended M5 (1963–79), M6 (1980–91) |
| Branch | `master` (all cloud branches incl. `m1/title-screen` merged 2027-01-01) |
| **▶ NEXT ACTION (LLM)** | `UI-01` **Verify + finish main menu** — compile/run the merged title screen, wire menu→game, add `.review/` card (§3 #1, §0) |
| **▶ NEXT ACTION (human)** | `DEC-01` Engine pin (5.9 vs 5.8); `M0-01` GUI first-open warnings |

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

## 1. LLM quick-start (do this first)

1. Pick the first `[ ]` `P0` `LLM` row in **§3 START HERE** (or the active milestone in §5).
2. Branch from `master`: `git checkout -b <ID>-short-name`. One task, one branch,
   one concern per commit. Never commit unverified work to `master`.
3. Read the one `Docs/` page named on the task row; build with
   `Docs/Agent/TOOLCHAIN.md`; use `rtk` to stay token-efficient.
4. **Verify** (engine version + exit code + log/test, state headless vs GUI/PIE).
5. In the same commit: tick `[x]` with date + evidence (never delete rows, R2),
   update any invalidated doc, and write a `.review/` card for playtestable work (R11).
6. Explain in plain language to Derek what changed and how to test it.

## 2. Rules (binding on every agent)

| # | Rule |
|---|---|
| R1 | **Status honesty.** Done = built/tested with evidence (engine version, exit code, log/test, headless vs GUI). A file existing ≠ done. |
| R2 | **Only Derek removes completed items.** Agents tick `[x]` and append evidence; never delete, reword away, or bulk-clean completed rows. |
| R3 | **Refactor freely, document always.** Renames/moves/splits allowed with build/tests passing and `Docs/`, generator, `AGENTS.md`, this file in sync. |
| R4 | **No purchases, no secrets, no raw GIS in git.** Plugins/tokens/GIS downloads stay local (R8, `Docs/14`, `Docs/10`). Binary assets via Git LFS only. |
| R5 | **Never touch** MIT `LICENSE`, `archive/2015-legacy*`, or unaudited third-party assets (`LEG-05`). |
| R6 | **Docs first for design changes.** Update that `Docs/` page in the same commit; add `Docs/ADR/` if reversing a decision. |
| R7 | **Era discipline per campaign year.** 1954–1991 date-gated tech: Mk 48 (1972), Tu-142 (1968), P-3 (Aug 1962), Tartus (1971) — extends scope, does not repeal 1954 traps (`Docs/04`). |
| R8 | **Spike before committing to a plugin.** Gameplay talks to `UOceanManager`/`UBathymetryService`, never a vendor plugin directly. |
| R9 | **Human gates.** Purchases (`DEC-02/03`), engine pin (`DEC-01`), merging to `master`, secret handling, removing completed items or emptying `Graveyard/`. |
| R10 | **Keep this file short per task, complete per milestone.** One line per acceptance criterion; detail in `Docs/` and code comments. |
| R11 | **Playtest handoff.** Anything user-testable (menu, controls, dive, map, visuals, audio) gets a `.review/<ID>-name.md` card when deemed complete for Derek's review. |
| R12 | **Retire, don't delete.** Removed docs/skills/config go to `Graveyard/<original-path>` + row in `Graveyard/README.md`. |

**Done means:** [ ] code/data/docs committed on a branch · [ ] builds clean on stated engine version + tests pass · [ ] acceptance verified by execution (or marked `UNVERIFIED: needs GUI editor`) · [ ] `Docs/` + `TODO.md` updated + `.review/` card if playtestable.

**Tags:** `P0` next milestone gate · `P1` next+1 · `P2` planned · `P3` parked · Owner `LLM`/`HUMAN`/`BOTH` · Size `S` ≤½ day, `M` 1–3 days, `L` >3 days (agent-days).

---

## 3. START HERE — active queue (in priority order)

> This is the short, LLM-facing worklist. §5 holds the full milestone backlog
> with completed evidence. Always take the first unblocked `P0` `LLM` row.

| # | ID | Task | Pri | Owner | Size | Depends / accept |
|---|---|---|---|---|---|
| 1 | `UI-01` | **Main menu + harness smoke test:** build UE 5.9.0 with the merged `UI/MainMenuHUD` + `Core/MainMenuGameMode` (`§0`, `M1-06`), compile-verify the swell fallback, wire New Campaign/Continue/Options/Quit from menu → `M1_Nautilus`, run headless + PIE, add `.review/` card | P0 | LLM | S | **First task: proves compile, run, MCP/headless harness and `AGENTS.md` end-to-end.** Design `Docs/07` |
| 2 | `UI-02` | Pause menu, options (graphics/audio/difficulty), settings save/load | P1 | LLM | S | `UI-01` |
| 3 | `M1-03` | Walkable control room + attack centre greybox (salvage layouts `Docs/15` §A) | P0 | LLM | L | `M1-02` partial done; camera/collision |
| 4 | `M1-04` | First-person interaction (`InteractWithStation`) + manual ballast/plane panels; dive loop already works (§5) | P0 | LLM | M | `M1-03` |
| 5 | `M1-02` | Per-part rotational pivots (`Nautilus_Pivots.csv`) + masts raising | P0 | LLM | M | assembly done in §5 |
| 6 | `M1-01` | Groton theatre shell via generator (pen, docks, waterline terrain) | P0 | LLM | M | `GEO-02`, `M0-03` |
| 7 | `GEO-02` | Groton sample tiles: GEBCO heightfield + Natural Earth coastline → Landscape + CPU raster (offline `Tools/GeoPipeline/`) | P0 | LLM | M | `GEO-01`; depth-under-keel correct at 3 Groton points |
| 8 | `REF-02` | Licence-audit candidate GitHub projects in `Docs/Reference/External-Projects-Research.md` before any code/asset reuse | P1 | LLM | S | GPL never enters MIT `Source/` |
| 9 | `M0-01` | Open `.uproject` in **GUI editor**; record version + first-open warnings in `Docs/13` | P0 | HUMAN | S | `M0-02` done; `M0-06` |
| 10 | `DEC-01` | **Engine pin decision:** 5.9.0 vs 5.8.3; record ADR | P0 | HUMAN | S | `M0-01`; `Docs/14` |
| 11 | `M0-06` | `git lfs install` confirmation per clone (`git lfs env` clean) | P0 | HUMAN | S | — |
| 12 | `M0-04` | Live MCP re-verification after harness move (`list_toolsets` + `execute_python` + mutation) | P0 | BOTH | S | `M0-01`; `Tools/MCP/README.md` |
| 13 | `DEC-02` | Buy Oceanology? Only if verified 5.9/pinned build + `WTR-01` insufficient | P0 | HUMAN | S | `WTR-01`, `DEC-01` |

**Human gates (§4) / blocked items (§7)** never block an LLM from taking `UI-01` or `M1-03`.

## 4. Decisions pending (human — agents prepare, Derek decides)

| ID | Decision | Default if undecided | Evidence |
|---|---|---|---|
| `DEC-01` | Pin UE 5.8.3 vs stay 5.9.0 (affects Cesium + every Fab plugin) | Stay 5.9; build Cesium from source only if needed | `Docs/14`: Cesium v2.32 = 5.6–5.8 only |
| `DEC-02` | Purchase Oceanology (~$189, verify price/build) | No — built-in Water for M1 | `Docs/14`, `Docs/09` |
| `DEC-03` | Purchase NWH DWP2 (~$28, verify 5.8/5.9 build exists) | No — until M2 | `Docs/09` |
| `DEC-04` | Cesium: georeference-math only (offline tiles, no ion streaming) vs not at all | Math-only, offline | `Docs/03`, `Docs/14` |
| `DEC-05` | Confirm 1954–1991 phased horizon (M5/M6) as official scope | **Adopted 2026-12-24 per Derek's brief; baseline stays 1954–62** | `Docs/01`, `Docs/12` |
| `DEC-06` | Windows vs Linux as the primary desktop for GUI verification | Either; record which | `Docs/13` |

---

## 5. Milestones & full backlog

> Milestones are **gated**: a milestone starts only when the previous exit
> criteria are ticked with evidence. Completed rows stay for history (R2).

### M0 — Verification & decisions

**Exit:** GUI editor opens warning-clean on a desktop; `DEC-01` recorded; MCP live-verified;
Nautilus FBX imports at correct scale; `GenerateProject.py` runs headless end-to-end.

- [ ] `M0-01` GUI editor first-open + warnings log — P0 HUMAN S — *Accept:* version + warnings in `Docs/13`
- [x] `M0-02` Startup-map fix in `DefaultEngine.ini` — P0 LLM S — **DONE 2026-12-24 (live editor via MCP):** created empty `/Game/Maps/Transition.umap` (8.4 KB, LFS), switched `EditorStartupMap`/`GameDefaultMap`/`TransitionMap` to it. Not yet re-opened to confirm warning-free first-open (`M0-01` is Derek's).
- [x] `M0-03` `GenerateProject.py` implementation — P0 LLM L — **DONE 2026-12-24 (headless UE 5.9.0):** creates `/Game/Data` (7 DataTables from `DT_*.csv` via `FTableRowBase` structs in `Core/DataTableRows.h`, rows 6/7/3/12/5/5/5 verified), 22 stub Blueprints, `/Game/Maps/OpenOcean.umap`; idempotent; report `Saved/GenerateProjectResult.json`. Commandlet exit 0, log `Success - 0 error(s), 0 warning(s)` (also fixed 27-hex `ProjectID` → 32-hex GUID).
- [x] `M0-04` Live Unreal MCP verification (`Tools/MCP/README.md`) — P0 BOTH S — **DONE 2026-12-24 (agent, headless-side):** live GUI editor UE 5.9.0-61469031 (PID 1773961) + 92 toolsets + read-only `execute_python` + spawn `MCP_SmokeTest_Marker` + create/delete `/Game/MCP_SmokeTest`; cleaned up, no MCP errors.
- [x] `M0-05` Nautilus FBX import test — P0 BOTH M — **DONE 2026-12-24 (live GUI editor UE 5.9.0 via MCP):** 51 assets in `/Game/Meshes/Nautilus/` (26 SM + 12 M in `Exterior/`, 13 `UCX_` in `Collision/`); Hull **9805 × 840 × 916 cm**, 10,636 tris; collision OBJ needed `import_uniform_scale=100`. No import errors. `SourceAssets/Boats/USS_Nautilus_SSN571/README.md`.
- [ ] `M0-06` `git lfs install` confirmation per clone — P0 HUMAN S
- [x] `M0-07` Revert autogenerated `DefaultInput.ini` churn — P1 LLM S — **DONE 2026-12-24** (editor still rewrites it on every launch).

### M1 — Harbour vertical slice (Groton)

**Exit:** leave Groton surfaced, dive to periscope depth, depth-keep, return to pen — 1x,
walkable control-room greybox, helm+dive operable, no placeholder art claimed final.

- [x] `GEO-01` Geodetic↔ECEF↔ENU math in `UGeoCoordinateSubsystem` — P0 LLM M — **DONE 2026-12-24 (headless UE 5.9.0):** `double` WGS84, X=North/Y=East/Z=Up, origin Groton; 4 tests Success, exit 0; `ColdWarSubSimEditor Linux Development` exit 0.
- [ ] `GEO-02` Groton sample tiles: GEBCO + Natural Earth → Landscape + CPU raster — P0 LLM M — *Depends GEO-01*
- [x] `WTR-01` Water spike with built-in Water — P0 LLM M — **DONE 2026-12-24 (GUI editor + MCP):** `/Game/Maps/WTR_Spike`, `UOceanManager` on `TryQueryWaterInfoClosestToWorldLocation(IncludeWaves)`; `ColdWarSubSim.Water.SpikeQuery` Success; score table `Docs/14` §WTR-01. Buoyancy/perf/rebase unverified.
- [x] `WTR-02` `UOceanManager` backed by chosen plugin — P0 LLM M — **DONE 2026-12-25 (headless + live PIE):** `SampleBoatWaveHeight` at bow/stern; `ASubmarinePawn` rides mean wave; tests `ColdWarSubSim.Water.BoatSamplesBowStern` + `SpikeQuery` Success; live PIE `/Game/Maps/M1_Nautilus` confirmed. Caveat: symmetric wave field at origin makes 180° swap check degenerate.
- [ ] `M1-01` Groton theatre shell via generator (pen, docks, waterline terrain) — P0 LLM M — *Depends M0-03, GEO-02*
- [ ] `M1-02` Nautilus assembled from FBX parts with pivots — P0 LLM M — **PARTIAL 2026-12-25:** `BP_Nautilus` (`ANautilusPawn`, movable root) + all 26 parts at relative identity + `BP_HelmStation`/`BP_DiveStation` + `WaterBodyOcean`, overall 9835 × 999 × 1873 cm; moves/dives as one unit in PIE. **Remaining:** child scene components at `Nautilus_Pivots.csv` centres for rudder/planes/screws + masts raising.
- [ ] `M1-03` Walkable control room + attack centre greybox (`Docs/15` §A) — P0 LLM L
- [ ] `M1-04` Helm + Dive stations operable in first person; dive/surface/depth-keep — P0 LLM M — **PARTIAL 2026-12-25 (headless + live PIE, UE 5.9.0):** `FSubmarineDynamics`, `ASubmarinePawn`/`ANautilusPawn`, `AHelmStation`/`ADiveStation` orders; `ColdWarSubSim.Dive.*` (4) + `Boat.StationOrders` Success, 11/11, exit 0; PIE 12 kn + course 45 → periscope depth 13.27 m → 30 m → surfaced, 0 errors. **Remaining:** first-person camera + `InteractWithStation` (M1-03), manual ballast/plane panels, mesh pitch/roll. Design: `Docs/Design/16-Boat-Dive-Model.md`.
- [ ] `M1-05` Underwater look: fog/depth colour/god-ray post-process behind `UOceanManager` — P1 LLM M
- [ ] `M1-06` Title screen + swell fallback (merged from `m1/title-screen` 2026-12-27) verified — **P0 LLM S (folded into `UI-01`)** — *Accept:* editor build exit 0; `AMainMenuHUD` appears on Play from `/Game/Maps/Transition`; `Written` lists the menu strings; `GetWaveHeightAt` returns the swell field in a world without water bodies
- [ ] `DEC-02` (see §4) Oceanology purchase gate — P0 HUMAN S — *Depends WTR-01*

### M2 — Transit & planet (the killer feature)

**Exit:** Groton → GIUK-gap transit at 1024x with ≥2 scripted events,
arriving at correct geodetic position; origin rebase invisible.

- [ ] `GEO-03` `UWorldOriginManager` rebasing (`SetNewWorldOrigin`) integrated with GEO-01 — P0 LLM M
- [ ] `GEO-04` Global tile streaming by lat/long + coastline distance-field — P0 LLM L — *Depends GEO-02*
- [ ] `GEO-05` `UBathymetryService` CPU queries + `UCoastlineManager` theatre lookup — P0 LLM M
- [ ] `TIME-01` Campaign clock (`double`) + transit dead-reckoning (32x–4096x), events every ~10 sim-min; `SetGlobalTimeDilation` 0.25x–4x only — P0 LLM L — `Docs/06`
- [ ] `TIME-02` Chart-table view in transit (nonlinear zoom, dynamic lat/long grid, ruler/protractor, click-to-plot) — P1 LLM M — `Docs/15` §C.2
- [ ] `WTR-03` Submersible hydrodynamics (custom or NWH DWP2 per `DEC-03`) — P1 LLM L
- [ ] `M2-01` Polar-cap behaviour stub (under-ice transit, no GPS/north issues) — P2 LLM M (Operation Sunshine 1958)

### M3 — Combat

**Exit:** a playable convoy attack and a playable evasion — both winnable and losable — vs Whiskey-class AI.

- [ ] `M3-01` TDC + periscope attack loop (manual at Subnut, assisted at Landlubber) — P0 LLM L — *Refs: 2016 GDD; OpenSSN / Auto-TMA-console (`Docs/Reference/External-Projects-Research.md`), study math, do not port GPL*
- [ ] `M3-02` Torpedoes Mk 14/16 (+Mk 37 from 1957): tubes, reload, dud/circle-runner — P0 LLM M — `mark14_Torpedo.blend` in archive
- [ ] `M3-03` Detection model: passive sonar, thermocline, speed/depth (`Docs/05`) — P0 LLM L
- [ ] `M3-04` AI: submarine attack/evasion, escorts, MPA (P-2), coastal battery (Sopka 1958) — P0 LLM L
- [ ] `M3-05` Damage, flooding, emergency blow, damage control — P1 LLM M
- [ ] `M3-06` Sonar/radar/radio stations operable in first person — P1 LLM M

### M4 — Campaign 1954–1962 (baseline game)

**Exit:** one full campaign year (1954–55) playable start-to-finish on either side; US GUPPY→Nautilus and Soviet Whiskey paths.

- [ ] `M4-01` Campaign manager: patrols, port time, logistics, captain's log, HQ traffic — P0 LLM L
- [ ] `M4-02` Crew system: skills, morale, fatigue, promotions/medals; officer departments — P0 LLM L
- [ ] `M4-03` Date-gated tech unlocks (SH5 `.upc`-style) + Landlubber→Subnut difficulty — P0 LLM M
- [ ] `M4-04` Second theatre beyond Groton (Polyarny/Barents or GIUK) — P1 LLM L
- [ ] `M4-05` Soviet campaign shell: Whiskey prologue → November (1959) — P1 LLM M — verify `Content/Data/*.csv`
- [ ] `M4-06` Save/load (`ColdWarSaveGame`) incl. campaign clock + geodetic state — P1 LLM M

### M5 — Extended eras, 1963–1979 (`DEC-05`)

**Exit:** campaign clock runs past 1962; each year's content gated by historical availability (verify `Docs/04`).

- [ ] `M5-01` US boats: Skipjack (1959 hull, gated), Thresher/Permit (1961+) — P2 LLM L
- [ ] `M5-02` Soviet boats: Romeo, Golf, Juliett, Echo — P2 LLM L
- [ ] `M5-03` Threats/weapons by date: P-3 (1962), Mk 48 (1972), Tu-142 (1968, AI only), towed arrays — P2 LLM M
- [ ] `M5-04` SSBNs as **non-playable** strategic actors only — P3 LLM M

### M6 — 1980–1991 (`DEC-05`)

**Exit:** campaign playable to 1991; alt-history war state resolves by performance, not script.

- [ ] `M6-01` 1980s classes/threats (Los Angeles 1976+, Sierra/Akula late-80s, Tomahawk-era) — P2 LLM L
- [ ] `M6-02` 1991 endgame: war-termination logic + epilogue state — P2 LLM M
- [ ] `M6-03` Late-era bases/pen upgrades (Holy Loch closed 1992) — P3 LLM S

### M7 — Post-launch investigations (parked)

- [ ] `M7-01` Wolfpack-style co-op multiplayer stations — P3 (investigation only)
- [ ] `M7-02` Runtime mod scripting language (`Docs/08`) — P3
- [ ] `M7-03` UK/Canadian/Danish playable boats (2016 wishlist) — P3

### UI, harness & asset infrastructure (cross-cutting)

- [ ] `UI-01` Main menu + harness smoke test — **P0, first LLM task (see §3 #1)**
- [ ] `UI-02` Pause menu, options, settings save/load — P1 LLM S
- [ ] `UI-03` First-person HUD: gauges, station prompts, compass/depth — P1 LLM M
- [ ] `UI-04` Camera/view manager: first-person interior, bridge/external, periscope, vehicle/chase, tactical map — P1 LLM M
- [x] `HARN-01` Repo/harness restructure, `AGENTS.md` + `Docs/Agent/`, `Graveyard/`, `.review/`, external research — **DONE 2027-01-01** (merged `chore/ue-launch-script` into `master`; moved `Blender/README.md`→`Docs/Reference/Blender-UE5-Pipeline.md`, `Blender/Nautilus/EXPORT-CHECKLIST.md`→`Docs/Reference/Nautilus-Export-Checklist.md`, `Docs/16-*`→`Docs/Design/`; rewrote `AGENTS.md`/mirrors/`opencode.json`/`TODO.md`; added `Docs/Agent/{WORKFLOW,TOOLCHAIN,SKILLS}.md`, `Docs/Reference/{REPO-MAP,External-Projects-Research}.md`, `Graveyard/README.md`, `.review/README.md`. No UE code changed, so engine build not re-run by this task)
- [ ] `REF-02` Licence-audit `Docs/Reference/External-Projects-Research.md` candidates before reuse — P1 LLM S

### Legacy salvage & Drive intake (cross-cutting)

- [x] `LEG-01` Download 2016 UE4 Drive files + manifest — P0 HUMAN S — **DONE 2026-12-24:** 3 zips + 3 GDD `.docx` in git-ignored `Reference/DriveDrop-20261224/`; hashed manifest (417 files). `Docs/15` §B/C.
- [x] `LEG-02` Inventory & licence audit of Drive drop — P0 LLM M — **DONE 2026-12-24:** UE 4.13.1 OpTrident stock template; Continuity UE 4.7.3 BP prototype w/ binary-only DotCam DC Ocean Plugin; 2016 SVN project **not** in drop. GDDs → `docx-text/*.txt`. Nothing imported into UE5.
- [ ] `LEG-03` Salvage OE (2015) compartment layouts into M1 greybox — P1 LLM M — *Depends M1-03*
- [ ] `LEG-04` Salvage thermocline equations into C++ `DetectionModel` (+tests) — P1 LLM M — *Depends M3-03*
- [ ] `LEG-05` Audit 2015 third-party packs per-asset before *any* reuse — P2 LLM M — *Default: do not reuse*
- [ ] `LEG-06` Reconcile 2016 story start (Tang 1946–48, dynamic 1946–49) vs GUPPY/Pampanito prologue — P2 HUMAN S — `Docs/01`, `Docs/15` §C.2
- [ ] `LEG-07` Promote 2016 GDD material into labelled proposals in `Docs/` (tech tree `M4-03`, ranks `M4-01`, acoustics `M3-03`, port checklist `M1-01`, map tools `TIME-02`, opening cutscene `Docs/01`, storm render/logo as art reference) — P1 LLM M

## 6. Workstream index

| Workstream | Tasks | Gate |
|---|---|---|
| UI / harness | `UI-01…04`, `HARN-01`, `REF-02` | Main menu + playable UI |
| Geo (planet) | `GEO-01…05` | M2 exit (500 km leg) |
| Water | `WTR-01…03`, `DEC-02/03` | M1 exit, M2 hydrodynamics |
| Time/transit | `TIME-01/02` | M2 exit (1024x GIUK leg) |
| Boat/interior | `M1-02…04`, `M3-06` | M1 exit |
| Combat/AI | `M3-01…05` | M3 exit |
| Campaign | `M4-01…06`, M5, M6 | M4 exit (1954–55 full year) |

## 7. Blocked items

| ID | Blocked by | Unblocker |
|---|---|---|
| `DEC-02` Oceanology purchase | `WTR-01` + `DEC-01` + Fab 5.9/5.8 build check | Human |
| `DEC-03` NWH DWP2 purchase | Verified 5.x build exists | Human (Fab check, then buy) |
| GUI-only verification (M1 exit, `M0-01`, `M0-04`) | A desktop with display + GPU | Human (`DEC-06`) |

## 8. Done log (agents append — **only Derek removes**, R2)

**Merge 2026-12-27→2027-01-01:** `chore/ue-launch-script`,
`feat/nautilus-exterior-first-pass` and `m1/title-screen` merged into `master`.
Conflict resolutions: verified Water-plugin backend + plugin-free swell
fallback (`UOceanManager`), verified `Transition` startup map +
`GlobalDefaultGameMode`/`GameInstanceClass`, verified `GenerateProject.py` +
`MainMenu`/`GrotonHarbour` shells and menu BPs; duplicate
`Campaign/ColdWarDataRows.h` dropped in favour of `Core/DataTableRows.h`.
New m1 code is **written, not compiled or run** — see §0 / `UI-01`.

**Verified on this Linux host, 2026-12-23** (UE 5.9.0, `/opt/unreal-engine`):
- [x] `master` clean UE5-only tree; 2015 tree preserved on `origin/archive/2015-legacy` (`2e5cfcd`)
- [x] `ColdWarSubSimEditor Linux Development` builds exit 0; headless Python commandlet loads the module
- [x] Skeleton fixes committed (includes, AI/Navigation deps, UPROPERTY initialisers, `.uproject` plugins: Water, Python, EditorScripting, ModelContextProtocol, AllToolsets)
- [x] Blender 5.3.1 + `mcp-for-blender` addon installed; `git-lfs` 3.8.1 present

**Verified 2026-12-24:**
- [x] USS Nautilus exterior first pass (`SourceAssets/Boats/USS_Nautilus_SSN571/`): 26 meshes / 25,586 tris, per-part FBX, LOD1/2, `UCX_*` collision, 9 proof renders — Blender-headless only
- [x] Live Blender MCP validated (`get_addon_status`, `get_scene_info`, `look`, `execute_blender_code`)
- [x] **Live Unreal MCP validated** (`M0-04`): `list_toolsets` 92 toolsets, read-only `execute_python`, spawn/destroy actor + create/delete `/Game/MCP_SmokeTest`; no MCP errors in log digest
- [x] Repo hygiene (Reference/, zips, caches ignored); Unreal MCP headless smoke PASS (`mcp_smoke.py live --port 8000`)
- [x] Water/terrain research pass → `Docs/14` (Cesium v2.32 = UE5.6–5.8)
- [x] This TODO restructured to industry format; `Tools/inventory_drop.py` + GitHub templates added
- [x] **Google Drive backup recovered & inventoried** (`LEG-01`/`LEG-02`, 417 files); 2016 SVN project itself remains missing
- [x] **Archive branch removed from remote** (2026-12-25): tarball `$HOME/Documents/coldwar-archive-2015-legacy.tar.zst` (1.7 GB), local backup `archive/2015-legacy-backup` (do not push), plain clone small, master history untouched

## 9. Parked / out of scope until gated

- SSBN/ballistic-missile *playable* systems, nuclear depth charges as player weapons, multiplayer (M7), runtime mod scripting.
- Runtime Cesium ion streaming in the shipped game — offline tiles only (`Docs/03`, `DEC-04`).
- Fluid Flux as "the ocean" — harbour shallows only, if ever (`Docs/14`).

## 10. Verification commands (Linux host, UE 5.9.0)

```bash
# Build editor target (exit 0 required) — rtk err keeps output compact
/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
  -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex 2>&1 | rtk err

# Headless generator / Python commandlet
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -run=pythonscript -script="$PWD/Tools/EditorPython/GenerateProject.py" -unattended -nullrhi -AgentMode

# Nautilus asset pipeline (Blender 5.3.1 headless)
./Tools/nautilus.sh all && ./Tools/nautilus.sh check

# Log triage
python3 /opt/unreal-engine/Engine/Extras/AgentTools/ue_log_digest.py ColdWarSubSim/Saved/Logs/ColdWarSubSim.log

# Drive-drop inventory
python3 Tools/inventory_drop.py Reference/DriveDrop-20261224 --hash \
  --out Reference/DriveDrop-20261224/manifest.md
```

## 11. Pitfalls (read before running the editor)

- Launching the editor rewrites `Config/DefaultInput.ini` — revert autogenerated churn unless intentional (`M0-07`).
- `AndroidFileServer` stays disabled in `.uproject` (it rewrites `DefaultEngine.ini`).
- Blender metres → UE centimetres: Convert Scene Unit ON, scale 1.0 (`M0-05`); collision OBJ needed scale 100.
- UE 5.9 MCP settings path is `/Script/ModelContextProtocol.ModelContextProtocolSettings`.
- Never claim "verified" without engine version + exit code + log result (R1).
