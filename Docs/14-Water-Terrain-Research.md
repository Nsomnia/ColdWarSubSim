# 14 — Water & Terrain Research (UE5)

> **Date:** 2026-12-24. **Method:** Epic/Cesium primary docs + GitHub
> API/`gh` repo search (stars, last push, licence, archived flag).
> The `websearch` tool was unavailable (payment wall) on this date, so
> every claim below is tied to a fetched primary source or a GitHub
> record — re-verify before spending money. Companion decision task:
> `WTR-01`/`GEO-01`/`DEC-01` in `TODO.md`. Design context: `Docs/03-World-Ocean.md`.

## TL;DR

1. **There is no maintained, free, UE5-native "real ocean + planet"
   solution.** The famous community projects are UE4-era and stale.
2. **Cesium for Unreal is real, free (Apache-2.0), and actively
   maintained — but the latest release (v2.32.0, 2026-12-01) supports
   UE 5.6/5.7/5.8 only, not 5.9.** Using it on this host's UE 5.9.0
   means building from source (unverified) or pinning the project to
   5.8. This is the single biggest open decision (`DEC-01`).
3. **Oceanology + NWH DWP2 (paid, Fab) remain the leading commercial
   picks, but a 5.9 build for either is still unverified.** Do not buy
   until the Fab listing for 5.9 is checked and a spike passes.
4. **The built-in Water plugin is fine for the M1 harbour slice only**
   (Epic docs: spline water bodies, Gerstner waves, buoyancy; no
   underwater rendering, no bathymetry, flat local surface).
5. **Regardless of water plugin, the globe must be ours:** geodetic
   (`double` lat/long/depth) authoritative state + local ENU view +
   origin rebasing + offline GEBCO/Natural Earth tiles. That layer is
   already stubbed in `Source/ColdWarSubSim/Geo/` and is
   plugin-independent — build it first, behind `UOceanManager`.

## Water options

| Option | Type | UE5 support (verified 2026-12-24) | Fit for this game | Verdict |
|---|---|---|---|---|
| Built-in **Water plugin** (`WaterBodyOcean`, Gerstner, buoyancy) | Epic, free, enabled in `.uproject` | Ships with 5.9; Epic Water System docs fetched 2026-12-24 | Harbour surface, wake/ripples, pontoon buoyancy. No underwater look, no FFT spectrum, no bathymetry awareness, not a planet | **Use for M1 slice.** Prototype only. |
| **Oceanology** (Galidar, Fab, ~$189 Nov 2026) | Commercial, C++ source | **5.9 build unverified** — prior survey found 5.7/5.8 listings (Oct 2026). Check Fab before buying | Only surveyed option combining infinite/quadtree ocean, surface+underwater rendering, buoyancy queries, foam, shorelines | **Leading candidate. Spike-gated purchase (`DEC-02`).** |
| **NWH Dynamic Water Physics 2** (Fab, ~$28) | Commercial hydrodynamics | **5.9 build unverified**; 5.8 support was not confirmed in Nov 2026 survey | Mesh-driven buoyancy/hydrodynamics incl. underwater, on top of a wave-height query | **Candidate for M2.** Buy only after a 5.9 build is confirmed. |
| **Fluid Flux** (Fab) | Commercial shallow water | Docs (prior survey): open-world not supported, domain capped ~10×10 km | Harbour shallows showcase only | **Defer.** Never the ocean. |
| **UE4-OceanProject/OceanProject** (GitHub) | Community, UE4 | ★1,397 but **last pushed 2021-05-26**, no licence file | The 2015 project's starting point (FFT ocean + sky + buoyancy + time) | **Reference only.** No maintained UE5 fork found. Do not depend on it. |
| **ufna/VaOcean** | Community, UE4 | ★300, **archived/DEPRECATED**, last push 2019 | Historical reference | Dead end. |
| **haolange/InfinityOcean** | Community, C++ | ★34, last push 2023-12-12, MPL-2.0 | Ocean/leak/river sim claims | Stale; MPL copyleft needs review. Not a dependency. |
| Recent UE5 experiments: `BjoernTroldahl/Unreal-iFFT-Ocean-Simulation` (UE 5.3, MIT, ★3), `Ardeshir-Rashidi/Unreal-Engine-5-Niagara-Ocean-Simulation` (UE 5.4 FFT/Niagara, no licence, ★20), `dpdstudiohq/OpenTide` (UE 5.8, MIT, ★0, Dec 2026), `N3onNarwhal/OceanResearch` (Gerstner+buoyancy, MIT, ★1), `fakersno/perihelion` (UE 5.8 cube-sphere planet + FFT ocean, MIT, ★1) | Community, small | All young/low-adoption at survey date; none proven at planet scale with submersibles | Useful as **code reference** for FFT/Gerstner/buoyancy patterns if Oceanology fails | Watch-list only. Evaluate individually in `WTR-01` spike; **do not adopt unproven code as core infra.** |

GitHub search (`unreal ocean`, `unreal gerstner`, `GEBCO unreal`,
`unreal earth globe`, 2026-12-24): **no** maintained UE5 planet/earth
project and **no** GEBCO→UE pipeline repo exist. Terrain-from-real-data
must be built in-house (GeoPipeline) or via Cesium tiles.

## Terrain / planet-scale options

| Option | What it gives | Limits for this game |
|---|---|---|
| **Cesium for Unreal** (`CesiumGS/cesium-unreal`, ★1,281, Apache-2.0, pushed 2026-12-11; samples ★231) | WGS84 globe, `CesiumGeoreference` lat/long↔UE, origin shifting, 3D Tiles streaming, physics/landscape integration | **v2.32.0 supports UE 5.6–5.8 only (release notes, fetched).** Runtime streaming needs Cesium ion (paid tiers) or self-hosted tiles — the game must ship **offline**, so Cesium ion content cannot be the shipped world. Cesium+Oceanology+Chaos interplay unverified. |
| **In-house geodetic layer** (already stubbed: `FGeodeticPosition`, `UGeoCoordinateSubsystem`, `UWorldOriginManager`, `UBathymetryService`, `UCoastlineManager`) | Plugin-independent ECEF↔ENU math in `double`, origin rebasing, CPU bathymetry queries | We own it and must test it — but it works on any engine version and with any water plugin. **This is the baseline plan.** |
| **UE Landscape + World Partition** (Epic docs fetched 2026-12-24) | Landscape heightmap tiles, WP cell streaming (default cell 128 m, loading range 256 m), HLODs, OFPA | Designed for tens of km, not a globe. **Use inside hand-built theatre levels (ports/pens) only** — never as the planet. WP warns beyond ~4 km extent when streaming is disabled. |
| **Large World Coordinates** (UE5 default) | `double` world positions, big-map precision | Necessary but not sufficient: float rendering near camera still needs origin rebasing over thousands of km. Hence the ENU layer above. |
| **GEBCO 2023/2024 + Natural Earth** (offline pipeline, `Tools/GeoPipeline/`) | Bathymetry (~450 m cells), coastline vectors, distance-field tiles for foam/shallow colour | Raw data never committed (`Docs/10-Data-Sources.md`). No existing UE importer found — `build_coastline_tiles.py` + Landscape heightmap export is ours to finish (`GEO-02`). |

## Recommended architecture (provisional, spike-confirmed in M1)

```
Authoritative:  FGeodeticPosition (double lat/lon/depth) — all gameplay/AI/campaign
View:           local ENU frame at player, rebased by UWorldOriginManager (UE cm, floats)
Terrain CPU:    UBathymetryService (GEBCO raster) + UCoastlineManager (NE distance field)
Terrain GPU:    Landscape tiles near coasts/ports; Cesium 3D Tiles only if DEC-01 picks Cesium
Ocean GPU/CPU:  UOceanManager interface → Water plugin (M1) → Oceanology (if spike passes)
Underwater:     post-process in UOceanManager (fog/depth colour/god rays) — plugin-independent
Time:           campaign clock + transit dead-reckoning (Docs/06) — never SetGlobalTimeDilation >4x
```

## Spike plan (feeds `DEC-01`/`DEC-02`, tasks `WTR-01`, `GEO-01`)

1. **Water spike (2–3 days max):** one harbour scene, boat surfaced +
   at periscope depth, candidates in order: built-in Water → Oceanology
   trial/5.9 build if available → best community reference. Score:
   wave-height query API, underwater visibility, buoyancy for a
   submersible hull, performance, origin-rebase behaviour. Record in
   this doc; **human approves any purchase.**
2. **Geo spike:** Groton→500 km leg in the ENU frame with rebasing;
   round-trip error < 1 m; depth-under-keel from a GEBCO sample tile.
   Cesium variant only if a 5.9 build is verified or `DEC-01` pins 5.8.
3. **Decision:** Derek picks engine pin (5.8 vs 5.9-source-build) and
   water plugin. Record as ADR in `Docs/ADR/`, update
   `Docs/03-World-Ocean.md` + `09-Tech-Stack.md` in the same commit.

## WTR-01 spike result — built-in Water plugin (verified 2026-12-24, UE 5.9.0)

**Scene:** `/Game/Maps/WTR_Spike` (created in the live GUI editor via Unreal MCP):
one `WaterBodyOcean` + `WaterZone` at the origin, default `Water_Material_Ocean`
material and `GerstnerWaves_Ocean` waves asset. Ocean `ocean_extents` default
= 51200 cm (512 m) each axis — a tile/LOD extent only; the query treats an
ocean as an infinite plane (see "query semantics" below).

**Code:** `UOceanManager` (`Source/ColdWarSubSim/Geo/OceanManager.*`) implemented
against the Water plugin: `QueryWaterAt`/`GetWaveHeightAt`/`IsUnderwater`/
`SetSeaState` use `UWaterBodyComponent::TryQueryWaterInfoClosestToWorldLocation`
with `ComputeLocation|ComputeNormal|ComputeVelocity|ComputeDepth|IncludeWaves`
— **not** the Blueprint-callable `GetWaterSurfaceInfoAtLocation`, which does
*not* include waves. The `Water` module is a dependency of `ColdWarSubSim`
(`ColdWarSubSim.Build.cs`). Gameplay talks only to `UOceanManager` (R8).

**Automation test:** `ColdWarSubSim.Water.SpikeQuery` (in
`Plugins/ColdWarSubSimTests/Source/ColdWarSubSimTests/WaterSpikeTests.cpp`),
run in the live GUI editor world with WTR_Spike loaded: **Success** (1/1,
0 errors). Measured output (editor log, 2026-12-24):

| Measurement | Value |
|---|---|
| `QueryWaterAt(origin)` | ok; surface Z = **8.9 cm**, depth **3008.9 cm** (30 m ocean default) |
| Wave height at origin, sea state 0 | **0.89 cm** (Gerstner, evaluated at editor world time) |
| Wave height samples (0,0), (10,5), (20,10), (30,15), (40,20) m | **0.89, −1.12, 1.16, 1.87, 10.89 cm** — spatially varying, real wave field |
| `GetMaxWaveHeight()` | **508.12 cm** (5.08 m — Gerstner ocean asset max) |
| `SetSeaState(0)` → `SetSeaState(12)` wave scale at origin | 0.89 → **35.45 cm** (0.1x → 4.0x multiplier applied in `UOceanManager`) |
| `IsUnderwater(surface − 5 m)` / `(surface + 5 m)` | **true / false** |
| Query at (50 km, 50 km, 0) | ok (ocean = infinite plane; "closest" query is not a containment test) |

**Score vs the WTR-01 criteria (Docs/14 spike plan):**

| Criterion | Built-in Water | Notes |
|---|---|---|
| Wave-height query API | **Yes, C++ only** | `TryQueryWaterInfoClosestToWorldLocation(..., IncludeWaves)` → `FWaveInfo.Height` (cm) + normal. `GetWaterSurfaceInfoAtLocation` (BP-callable) omits waves. Wave animation follows the world tick (editor world time static → samples above are a snapshot, not a time series). |
| Underwater visibility | **Partial** | Plugin ships `M_UnderWater_PostProcess_Volume`/`_Mesh` and marina water material; no god rays/caustics in the base slice. M1-05 must own its post-process behind `UOceanManager`. |
| Buoyancy for a submersible hull | **Unverified** | Plugin has `UBuoyancyComponent` + `ABuoyancyManager` (spherical pontoons, async path) for surface floats; adding/configuring pontoons from Python hit editor-API friction (BP subobject), so no float test was run. **M2/WTR-03 must prove it in C++**; a submerged hull (7 m beam, 98 m long) is not a pontoon boat. |
| Performance | **Not measured** | Needs a `stat` capture with the water mesh on; defer to M1-05. |
| Origin rebase behaviour | **Untested** | Queries are world-absolute; `UWorldOriginManager` (`GEO-03`) must re-query after `SetNewWorldOrigin`; deferred. |

**Verdict:** the built-in Water plugin is **sufficient as the M1 spike/slice**
(real Gerstner wave heights, wave normal, depth, underwater flag, max wave
height, sea-state scaling via `UOceanManager`). It is **not** the shipping
ocean: no underwater post-process suite, buoyancy unproven for a submersible,
no storm modes/FFT. `DEC-02` (Oceanology purchase) stays *gated* on its UE 5.9
build and this spike — the spike does not force a purchase for M1.

## Scratch repositories placed 2026-12-25 (evaluated, not adopted)

Derek cloned two community UE ocean repositories into git-ignored `scratch/`
for the `DEC-02` evaluation; neither is a dependency of this project.

| Repo | What it is | Licence / status | Verdict for M1/M2 |
|---|---|---|---|
| `Ardeshir-Rashidi/Unreal-Engine-5-Niagara-Ocean-Simulation` (`scratch/Unreal-Engine-5-Niagara-Ocean-Simulation`, UE **5.4** sample project) | FFT ocean in Niagara + custom HLSL (`Content/OceanSystem`, `Ocean.umap`, `Ocean_Water` material, render targets per cascade) | No licence file in the repo; 5.4 project; **not on the 5.9 pin**, needs HLSL include-path rework | **Reference only** — FFT/Niagara pattern and cascade layout; not buildable as-is on 5.9; do not import its assets (licence unclear). |
| `Sartaq12/WaterInteractionPlugin` (`scratch/WaterInteractionPlugin`, v1.4.0, `"EngineVersion": "5.5.0"`) | FluidNinjaLIVE + **Oceanology** water-interaction FX (splashes/foam on Oceanology waters) | MIT; but its `.uplugin` **requires the Oceanology_Plugin** and the README requires FluidNinjaLIVE 1.9.54.3 (both paid, neither installed) | **Irrelevant until `DEC-02`** buys Oceanology (+ FluidNinja). Keep on the watch-list for M1-05/`WTR-03` water FX; nothing to integrate now. |

A partial `.crdownload`/RAR in `scratch/` is a torrent of Oceanology — the
official purchase gate (`DEC-02`) is unchanged; do not unpack or use it.

## 2016 lineage note (Drive recovery, 2026-12-24)

The recovered backup confirms this project's ocean history — and that
there is **no source to salvage**: `Continuity` (UE 4.7.3) embeds
DotCam's DC Ocean Plugin (the UE4 Community Ocean project) as a
**Win64 binary `.dll` only** (no C++ beyond `Build.cs`), with
Gerstner-wave (sum-of-8-sines) materials, underwater/wet-lens
post-process and `BP_BuoyantActor` content. The 2016 *Redwater* GDD
already planned the move this project still needs: FFT waveforms
instead of Gerstner, a runtime sea-state enum/weather lerp, and
feeding real terrain heightmap data into procedural coastlines/ocean
floor (`Docs/15` §C.2). Treat the Continuity ocean content as a
**visual/behavioural reference for `WTR-01`/`M1-05`** — rebuild it in
UE5, never import UE4.7 binaries. (The 2016 GDD also records having
to patch engine shader files — `DeferredShadingCommon.usf` /
`PostProcessDOF.usf` — for the old plugin: a cautionary tale for
preferring `UOceanManager`-isolated, plugin-swappable design, R8.)

## Sources (fetched 2026-12-24)

- Epic, *Water System* docs — https://dev.epicgames.com/documentation/en-us/unreal-engine/water-system-in-unreal-engine
- Epic, *World Partition* docs — https://dev.epicgames.com/documentation/en-us/unreal-engine/world-partition-in-unreal-engine
- Cesium for Unreal repo + v2.32.0 release notes (UE 5.6/5.7/5.8) — https://github.com/CesiumGS/cesium-unreal/releases/tag/v2.32.0
- Cesium platform page — https://cesium.com/platform/cesium-for-unreal/
- GitHub API repo searches quoted in tables above (2026-12-24).
- Fab prices/builds for Oceanology/NWH DWP2: **re-check on Fab at
  purchase time** — not verified here (Nov 2026 survey figures only).
