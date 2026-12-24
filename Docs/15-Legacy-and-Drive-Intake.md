# 15 — Legacy Salvage & Google Drive Intake

> Two legacy sources, two very different states. **2015 archive**:
> already in git, inventoried below. **2016 UE4 files (Google Drive)**:
> found by Derek on 2026-12-24, **not yet downloaded** — intake
> procedure at the bottom. Tasks: `LEG-*` in `TODO.md`.

## A. 2015 archive (`origin/archive/2015-legacy`, commit `2e5cfcd`)

Verified by `git ls-tree` on 2026-12-24: **1,233 files**, 37 commits
(11 Feb – 14 Mar 2015). This branch is **read-only evidence** — never
edit, rebase, or push to it (`AGENTS.md`).

### Inventory by top-level folder

| Folder | Files | Salvage value |
|---|---|---|
| `Reference Material/` | 587 | SSN-571 blueprints/plan views, GUPPY/fleet-boat system diagrams, NavSource/Flickr Nautilus photos. **Licence caution:** blueprints may be US Navy/GE property — reference for modelling, not shippable assets (`Docs/10-Data-Sources.md`). |
| `Possible Assets/` | 494 | Old Unity ocean experiments (Scrawks BRDF FFT ocean, Phillips ocean, Odival underwater test). 50 `.shader`, 65 `.cs` in the tree overall — **algorithm reference** for FFT ocean/buoyancy, not dependencies. |
| `Models Rigs Animations/` | 60 | Third-party BlendSwap packs (Spitfire, P-51, motorcycle, modern jet — mostly off-genre). **Licences unaudited; audit per asset before any reuse.** Prop/screw `.blend` files are the exception worth checking. |
| `gameMain/` | 25 | Thermocline test project: `Assets/Scripts/CreateGraph.cs` + `EquationTest.cs` (speed-of-sound-in-water). Seed logic for `DetectionModel` / `BathymetryService.GetSoundSpeedAtDepth`. |
| `UV Unwraps/` | 24 | UV/texture work incl. Mk 19 plotter/nav table. Reference. |
| `.blend Files/` | 18 | **The core 2015 modelling**: `USS Nautilus/Exterior/Boat_Main.blend` (+ no-mirror variant), 6 compartment `.blend`s (Attack Center/Control Room, Bow, Main Quarters & Galley, Engine Room, Reactor, Stern), dive valve controls, Mk 14 torpedo (×2). |
| `UI Design/` | 14 | Compass v1/v2, main overview display, map mockups (PSD/PNG) — UI reference only. |

### Salvage priority (when M1/M1.5 reaches the asset)

1. `Boat_Main.blend` — hull reference (superseded for exterior by the
   procedural `SourceAssets/Boats/USS_Nautilus_SSN571/` build, but
   still the dimension/fairing cross-check).
2. Compartment `.blend`s — interior layout for the walkable M1 greybox.
3. `mark14_Torpedo.blend` — torpedo mesh/texture reference for M3.
4. Thermocline C# — re-implement equations in C++ `DetectionModel`; cite source; **do not port Unity code verbatim** (licence/quality unknown).
5. UI mockups — look-and-feel reference for `ColdWarSubSim/Content/Blueprints/UI/`.

**Never** bulk-import `Possible Assets/` or BlendSwap packs. Ever.

## B. 2016 UE4 files on Google Drive (downloaded & inventoried 2026-12-24)

Derek found and downloaded the backup on 2026-12-24. Files arrived at
the repo root (3 zips + 3 `.docx`) and were **moved** into the
git-ignored scratch dir **`Reference/DriveDrop-20261224/`**
(`archives/`, `extracted/`, `docx-text/`, hashed `manifest.md` —
417 files, ~223 MB incl. extracted copies). `Reference/` is
git-ignored, so nothing binary enters git. Findings in §C below.
**Not** what was hoped for in one respect: the actual 2016 SVN
project (interiors/AI/torpedoes per the restart thread) is **not** in
this drop — see §C.1. The GDDs, however, are the real prize (§C.2).

### Intake procedure (for any future drop)

1. Download into `Reference/DriveDrop-<date>/` in this checkout.
   Keep original names. Do not unzip/reorganise the archives first.
2. Run: `python3 Tools/inventory_drop.py Reference/DriveDrop-<date> --hash --out Reference/DriveDrop-<date>/manifest.md`
3. Agents inventory and write findings into §C **before** opening
   anything in UE 5.9. UE4 assets do not import cleanly into UE5 —
   expect salvage (re-export meshes, rebuild Blueprints in C++), not copy-paste.

### Rules for the Drive material

- Nothing from the drop is committed except a **text manifest and
  findings** (binaries, zips and `.uasset`s stay in git-ignored `Reference/` or LFS).
- If the drop contains a usable UE4 project, experiments happen on a
  **scratch copy outside the repo**; only audited, licence-clean,
  re-exported assets enter `SourceAssets/` or `Content/` via LFS.
- Any marketplace/BlendSwap content inside the drop: licence audit
  first, per asset (`Docs/10-Data-Sources.md` rule 3).

## C. Drive findings (inventoried 2026-12-24)

### C.1 The projects (all UE4-era; none opens in UE 5.9 as-is)

| Item | What it actually is | Salvage verdict |
|---|---|---|
| `OpT_FromOldPC-*.zip` → `OpT-4_13_1/` | **UE 4.13.1** project skeleton. C++ is the stock template (`OpTrident` module + empty `AOpTridentGameMode`); `Content/` is empty except `.DS_Store`; `.uproject` lists 8 marketplace plugins (LowEntryExtStdLib, KantanCharts, RuntimeMeshComponent, Substance, UnrealJS, …) that are **not** in the drop. `Plugins/OceanPlugin/` is an empty folder. | No gameplay code to save. Only evidence of the 2016 engine/plugin baseline. |
| `OpTrident-*.zip` | The same 5 stock template source files, loose. | Duplicate of the above. Nothing extra. |
| `Continuity-*.zip` → `Continuity/` (**UE 4.7.3**, May–Jun 2015) | A *different* Derek prototype (first-person survival/crafting, from `TP_FirstPersonBP`), 388 files / 346 `.uasset`. Its value here is the embedded **DotCam "DC Ocean Plugin"** (UE4 Community Ocean project — the one in the 2015 README): `Content/Ocean/` (`BP_Ocean`, `BP_BuoyantActor`, Gerstner-wave material functions, underwater/wet-lens post-process, caustics) + `ShipsAndExamples/` (ManOfWar, FishBoat, cannons, iceberg). Plugin ships as a **Win64 binary `.dll` only** — no C++ source except `Build.cs`. | **Reference, not a dependency.** UE4.7 binaries will not run in UE5.9; Blueprint/material graphs are a visual/behavioural reference for `WTR-01`/`M1-05` (rebuild, don't import). `ShipsAndExamples` is almost certainly third-party/Epic example content — **licence audit before any reuse** (`LEG-05`). |
| SVN project (the real 2016 game) | Referenced throughout the GDDs (`blendertek.com/redwaterPTD`, SVN→Perforce plan) but **not in this drop**. The GDD (§5.1) claims working TDC basics, torpedo/damage prototypes and a map by mid-2016 — those live on that SVN, if anywhere. | Still missing. If the SVN/Perforce content ever resurfaces, it gets its own archive branch. Note: `RedwaterGDD §1.3.1.1` lists the SVN URL/username (password marked "removed") — do not copy credentials anywhere. |

### C.2 The GDDs (the real salvage — extracted text in `Reference/DriveDrop-20261224/docx-text/`)

| Doc | Size | Contents worth promoting into `Docs/` (as labelled proposals, `LEG-07`) |
|---|---|---|
| `RedwaterGDD.docx` — *Pre-Tech Demo GDD v0.12ptd*, rev. 14 June (2016) | ~7,700 words | Main classes (`GI_/GM_/PC_OperationTrident`, cf. current `ColdWar*` classes); naming conventions (already the house style); **controller/viewpoint debate** (3rd-person overview + character pawn vs ship pawn — current design chose FP walkable; record the evolution); story M1 tutorial → M2 war looming → M3 war declared → dynamic 1946–49 → nuclear goal; **Tang-class start 1946–48** variant (vs current GUPPY/Pampanito prologue — `LEG-06` decision); FFT-vs-Gerstner ocean plan + runtime sea-state enum; origin-rebasing vs level-streaming debate and "feed real terrain data" via heightmaps (validates current `GEO-*` approach); full **tech-tree list §4.5.1** (~35 upgrade lines → `M4-03`); **rank/ability ladder §4.7** (XO→Admiral: Engine Overload, Air Recon, Submarine Pack…); **acoustic model §4.8** (environmental data → per-encounter figure of merit → waterfall display → `M3-03`); v0.12 must-haves: TDC basics "working" (speed/range/heading/AoB, May 2016), 2-state sinking/damage, map requirements (nonlinear zoom, lat/long grid, ruler/protractor → `TIME-02`), home-port model checklist (bar, quonsets, cranes, buoys, modular piers → `M1-01`); full opening-cutscene script §6 (story asset for `Docs/01`). |
| `Project proposal.docx` — *GDD v4 "Demo Ideas Redux"*, Oct 2016 | ~1,500 words | Team-era (Aaron/Derek/SolarForge) ocean evaluation plan: VaOcean commit#69 FFT-on-GPU vs PhysicalWaterSurface vs Epic Water Surfaces vs Instant Swimmable Water, "reverse-engineer CommunityOcean" — the direct ancestor of today's `WTR-01` spike. SimpleTask list incl. **TDC port from openSSN/DangerDeep** (→ `M3-01` references), data-driven ships/quests via text/XML (already our CSV approach), 20×20 km map ceiling note, third-party-content audit rule (already R5/`LEG-05`). |
| `OpT GDD 3.0.docx` | ~107 words + images | Stub text (premise + Thresher rescue side-mission idea). Images are the salvage: a moody **2016 storm-sea surfaced-sub render** (candidate art-direction reference for `M1-05`/sea states) and the old **Operation Trident logo** (branding reference). RedwaterGDD's one image is a trivial `TorpedoTube` BP node screenshot. |

### C.3 Bottom line

- **Code worth saving: essentially none.** No custom C++ gameplay code
  exists in this drop (stock templates + a binary-only UE4.7 ocean
  plugin). The pre-tech-demo gameplay was Blueprint/SVN-side and is
  not here.
- **Design worth saving: a lot.** The 2016 GDDs are detailed,
  internally consistent ancestors of `Docs/00–12` and add concrete
  lists (tech tree, rank abilities, acoustic model, port checklist,
  cutscene) that the reboot docs summarised away. Promote via `LEG-07`.
- **Art worth saving: two images** (storm render, logo) as reference.

