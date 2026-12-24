# 09 — Tech Stack

## Ranked picks (as of November 2026 — verify before buying)

| Area | Pick | Notes |
|---|---|---|
| Engine | **Unreal Engine 5.8 (5.8.3)** | Current stable release (shipped mid-June 2026). UE 5.7 released 12 Nov 2025; UE 5.9 exists only as a preview. Pin the exact minor version in the `.uproject` (`EngineAssociation`) — Fab plugins are version-pinned. UE6 early access is targeted for late 2027; do not wait for it |
| Ocean | **Oceanology** (Galidar, Fab, ~$189) | Primary ocean + underwater. 7+ years of development, pure C++, actively supported, 5.7/5.8 builds listed Oct 2026. Verify the current Fab price and 5.8 build before buying |
| Hydrodynamics | **NWH Dynamic Water Physics 2** (Fab, ~$27.99) | Buoyancy/hydrodynamics layer on top of Oceanology's wave-height query; works underwater. **Verify a 5.8 build exists before buying** — 5.8 support was not confirmed in Nov 2026 |
| Harbour shallows (optional) | **Fluid Flux** | Only if harbour shallows become a showcase. Docs state open-world is not supported; domain capped at ~10x10 km |
| First slice ocean | Built-in **Water plugin** | `WaterBodyOcean`, two Gerstner layers. Prototype only — see `Docs/03-World-Ocean.md` |
| Georeferencing | **Cesium for Unreal** (free, Apache-2.0) | Georeference math + origin shifting. Offline tiles only at runtime; do not stream Cesium ion content in the shipped game. Cesium + Oceanology + Chaos interplay is **unverified** — spike in M1 |
| Coastline data | **Natural Earth** (public domain) | Global coastline vectors |
| Bathymetry data | **GEBCO** (CC BY 4.0) | 15 arc-second global grid |
| Modelling | **Blender** | Nautilus compartments from the 2015 archive re-exported via the pipeline in `Blender/README.md` |
| Automation | **Epic Unreal MCP (UE 5.8+, experimental)** + **headless Editor Python** | See `Tools/MCP/README.md` and `Tools/EditorPython/` |
| Source control | Git + Git LFS | Large assets (FBX, processed geo tiles) go through LFS. Never commit binaries without LFS |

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
   5.8 build.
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
