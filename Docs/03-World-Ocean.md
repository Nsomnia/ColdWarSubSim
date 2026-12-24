# 03 — World & Ocean

> **2026-12-24:** evidence pass in `Docs/14-Water-Terrain-Research.md` —
> Cesium v2.32.0 = UE 5.6–5.8 only, no maintained free UE5 ocean on
> GitHub, Oceanology/NWH 5.9 builds still unverified. The geodetic-core
> decision below is unchanged; plugin picks are spike-gated (`WTR-01`,
> `DEC-01/02` in `TODO.md`).

## The core architectural decision

**Authoritative position is geodetic, not Unreal.** The submarine and
every contact live in `double` latitude / longitude / depth (and ECEF
where needed). Navigation, campaign, AI and time-compressed movement
all run in geodetic space. Unreal coordinates are a *view* onto that
state, not the state itself.

**Local tangent frame at runtime.** The rendered world is centred on
the player: a local ENU (east-north-up) frame a few tens of kilometres
across, with the player near the origin. When the player travels beyond
a threshold, the origin is rebased (`UWorld::SetNewWorldOrigin`) and
nearby content is re-projected. Double-precision math in game code,
floats near the camera — the proven pattern for this genre.

**Cesium for Unreal** (free, Apache-2.0) supplies the georeferencing
machinery: `CesiumGeoreference` maps lat/long/height to Unreal
coordinates and back, with automatic origin shifting. Use it for the
math and origin management. **Do not stream Cesium World Terrain or
imagery at runtime** — the game ships its own offline terrain/ocean
tiles (below) and must work without a network connection or a Cesium
ion token. Whether Cesium's origin shifting cooperates with
Oceanology's infinite ocean and Chaos physics at runtime is
**unverified** — flag as a spike task in M1 (see `Docs/12-Roadmap.md`).

**World Partition only inside hand-built port levels**, never for the
globe. A global ocean as one World Partition level would need an
absurd cell count and HLOD set; it is designed for tens of kilometres,
not thousands.

## The ocean

- **Primary: Oceanology** (Galidar, Fab, ~$189 as of Nov 2026 — verify
  the current price and 5.8 build before buying). Gerstner waves,
  quadtree infinite ocean, buoyancy, storm modes, FFT ocean
  appearance, underwater rendering with god rays and caustics, foam
  generator, shoreline system, World Partition compatible,
  network-replicated, full C++ source. The only surveyed option that
  covers surface + underwater + infinite ocean in one package.
- **Hydrodynamics: NWH Dynamic Water Physics 2** (Fab, ~$27.99 as of
  Nov 2026 — verify a 5.8 build exists before buying). Mesh-driven
  buoyancy and hydrodynamics that work underwater, on top of
  Oceanology's wave-height query. This is the physics layer for the
  submarine and surface ships.
- **Harbour shallows (optional): Fluid Flux** — superb shallow-water
  simulation, but its docs state open-world is not supported and its
  coastline domain is capped at ~10x10 km. Buy only if harbour
  shallows become a showcase; never as the ocean.
- **First vertical slice only: the built-in Water plugin**
  (`WaterBodyOcean`, two Gerstner layers, pontoon buoyancy). Good
  enough to prove the harbour scene; not a real ocean spectrum, no
  underwater rendering, no bathymetry awareness, flat-plane only.
  **WTR-01 result (2026-12-24):** verified via `UOceanManager` +
  `ColdWarSubSim.Water.SpikeQuery` in `/Game/Maps/WTR_Spike` — wave
  heights from `TryQueryWaterInfoClosestToWorldLocation(IncludeWaves)`
  (0.89…10.89 cm across 40 m, 508 cm max, depth 3009 cm, sea-state
  scale 0.1x→4x). Buoyancy/perf/rebase unverified; plan stays the
  same — see `Docs/14` §WTR-01.
- **Dead end: UE4 OceanProject** (community, GitHub). The UE4-era
  community ocean the 2015 project used. No maintained UE5 fork was
  found. Useful as *reference* for FFT ocean + buoyancy + sky/time
  systems, not as a dependency. The 2015 project also evaluated
  Ocean4 (Unity Pro), Community Ocean Shader and Triton ($500, closed
  source) — the same lineage of thinking that leads to the Oceanology
  pick today.

## Coastlines and bathymetry — the data pipeline

| Dataset | Resolution | Licence | Role |
|---|---|---|---|
| Natural Earth coastline / land (`ne_10m_coastline`) | 1:10m, ~411k points | Public domain | Global coastline vectors. 50m set for the world map, 10m for regional rendering. Too coarse for harbours — supplement locally |
| GEBCO 2023/2024 Grid | 15 arc-seconds (~450–500 m) | CC BY 4.0 (attribution required) | Primary bathymetry + global terrain. Ideal for ocean floor and shelves; too coarse for pens/harbours |
| ETOPO 2022 (NOAA) | 15 arc-seconds | Public domain (US federal, not independently re-verified) | Alternative/supplement to GEBCO. Pick one as canonical to avoid seam mismatches |
| OpenStreetMap coastline | Very high detail where mapped | ODbL (attribution + share-alike for derived databases) | Harbour/pen detail and named ports. **Licence caution:** shipping an OSM-derived coastline database in a commercial game triggers share-alike considerations — get a licence read before using it in shipped data. Use for reference/authoring until cleared |
| NASA Blue Marble | 500 m–1 km mosaic | Generally public domain (verify the specific mosaic before shipping) | Optional world-map texture. Not needed for gameplay |

**Pipeline (offline, GDAL/QGIS/Python — see `Tools/GeoPipeline/`):**

1. GEBCO GeoTIFF → downsampled global heightfield (2–4 km cells for
   deep ocean, 500 m tiles near coasts) + Natural Earth coastline
   polygons.
2. Coastline → UE in two forms: (a) Landscape/PCG splines that carve
   terrain at the waterline for hand-built theatres; (b) a runtime
   **coastline distance-field texture** (signed distance to land,
   baked per tile) that the ocean material uses for foam and shallow
   colour. (b) is the scalable choice for a global ocean.
3. Terrain → UE as Landscape heightmap tiles (16-bit PNG/RAW) per
   region, streamed by lat/long. Deep-ocean tiles can be extremely low
   resolution — the player rarely sees the bottom.
4. **Bathymetry matters for gameplay more than visuals:** depth under
   keel, bottoming, and sound propagation need a CPU-side height query
   from the same GEBCO raster (`BathymetryService`), not the rendered
   Landscape.
5. Ports/pens: hand-authored from OSM + reference imagery, stored as
   data-table entries (name, lat/long, faction, facilities) that drive
   level streaming. See `ColdWarSubSim/Content/Data/DT_NavalBases.csv`.

**Keep raw GIS data out of the repo.** It is large and mostly derived;
ship only processed tiles, and record licences, versions and download
URLs in `Docs/10-Data-Sources.md`.

## Ports and pens as theatre levels

Naval bases, submarine pens and coastal approaches are separate,
detailed, hand-built levels (or World Partition sub-levels) loaded by
lat/long lookup when the player is near; the open ocean is procedural.
This matches the design: explore the boat and the pens in first person;
the ocean is transit. Signature pen: **Balaklava, Object 825 GTS** —
underground base in Mount Tavros, built 1954–61, 602 m central water
channel, caisson gates, submerged entry/exit.

## Sound and water column

The ocean is layered: surface duct, thermocline, deep sound channel.
The 2015 thermocline test project (speed of sound in water, graph
scripts in the archive) is the seed for `DetectionModel` — sound
speed vs depth bends sonar rays, creates shadow zones, and makes
"below the layer" a real tactical choice. See `Docs/05-NPC-AI.md`.
