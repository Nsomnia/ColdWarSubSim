# 09 — Tech Stack

> **2026-12-24 update:** full water/terrain evidence pass in
> `Docs/14-Water-Terrain-Research.md`. Key change: **Cesium for Unreal
> v2.32.0 supports UE 5.6/5.7/5.8 only (not 5.9)** and no maintained
> free UE5 ocean plugin was found on GitHub, so engine pin (`DEC-01`)
> and a water spike (`WTR-01`) gate every purchase below. `UOceanManager`
> isolation (R8) stands regardless.

## Ranked picks (as of November 2026 — verify before buying)

| Area | Pick | Notes |
|---|---|---|
| Engine | **Unreal Engine 5.9 (5.9.0)** | Installed at `/opt/unreal-engine` on the Linux host (CL 61469031); `.uproject` uses `EngineAssociation: 5.9`. Originally authored for 5.8.3 — confirm 5.9 with Derek before buying plugins; Fab plugins are version-pinned. UE6 early access is targeted for late 2027; do not wait for it |
| Ocean | **Oceanology** (Galidar, Fab, ~$189) | Primary ocean + underwater. 7+ years of development, pure C++, actively supported, 5.7/5.8 builds listed Oct 2026 — verify a 5.9 build and price before buying |
| Hydrodynamics | **NWH Dynamic Water Physics 2** (Fab, ~$27.99) | Buoyancy/hydrodynamics layer on top of Oceanology's wave-height query; works underwater. **Verify a 5.9 build exists before buying** — 5.8 support was not confirmed in Nov 2026 |
| Harbour shallows (optional) | **Fluid Flux** | Only if harbour shallows become a showcase. Docs state open-world is not supported; domain capped at ~10x10 km |
| First slice ocean | Built-in **Water plugin** | `WaterBodyOcean`, two Gerstner layers. Prototype only — see `Docs/03-World-Ocean.md` |
| Georeferencing | **Cesium for Unreal** (free, Apache-2.0) | Georeference math + origin shifting. Offline tiles only at runtime; do not stream Cesium ion content in the shipped game. Cesium + Oceanology + Chaos interplay is **unverified** — spike in M1 |
| Coastline data | **Natural Earth** (public domain) | Global coastline vectors |
| Bathymetry data | **GEBCO** (CC BY 4.0) | 15 arc-second global grid |
| Modelling | **Blender** | Nautilus compartments from the 2015 archive re-exported via the pipeline in `Docs/Reference/Blender-UE5-Pipeline.md` |
| Automation | **Epic Unreal MCP (built-in UE 5.9, experimental)** + **headless Editor Python** + **Blender MCP (`mcp-for-blender`)** | See `Tools/MCP/README.md`, `TODO.md` and `Tools/EditorPython/` |
| Source control | Git + Git LFS | Large assets (FBX, processed geo tiles) go through LFS. Never commit binaries without LFS |

**Fallback in code (M1):** `UOceanManager` queries the built-in Water plugin
when a water body exists (verified, `WTR-01`) and otherwise falls back to a
plugin-free swell model (four deep-water cosine trains, WMO
significant-wave-height table) so gameplay and the title screen still get wave
heights in a bare world. The fallback is written, not yet compiled. Neither is
a substitute for Oceanology's rendering, FFT appearance or underwater pass.

## What the engine does not give us

- No built-in underwater rendering (god rays, fog, caustics below the
  surface are custom or Oceanology's).
- No bathymetry awareness in the Water plugin.
- No Earth curvature or georeferencing (hence Cesium + the geodetic
  layer in `Source/ColdWarSubSim/Geo/`).
- No simulation clock beyond `DeltaTime` (hence the campaign clock in
  `Source/ColdWarSubSim/Time/`).
- The UE4 OceanProject has no maintained UE5 successor — it is
  reference material, not a dependency.

## Plugin buying order

1. Oceanology — needed for M1 (harbour vertical slice).
2. NWH DWP2 — needed for M2 (transit + handling), after verifying a
   5.9 build.
3. Fluid Flux — only if M1 harbour work shows the shallows need it.
4. Nothing else until a milestone demonstrates the need. Do not buy
   asset packs "for later".

## Versioning rules

- Pin UE minor version, plugin versions and Blender version in
  `Docs/13-Setup-Guide.md` and update them together.
- The `.uproject` lists only plugins the project actually enables.
  Oceanology/Cesium/NWH are **not** in the skeleton `.uproject` yet —
  they are added when bought and installed, and the addition is a
  commit of its own.
