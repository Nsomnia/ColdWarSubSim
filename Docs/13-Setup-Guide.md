# 13 — Setup Guide

> **No-compile note.** This skeleton was authored on a machine with no
> Unreal Engine installed. Nothing here has been compiled, opened in
> the editor, or run. The first desktop session is M0 verification
> (see `Docs/12-Roadmap.md`): open the project, record the exact
> engine version, and fix whatever the editor complains about before
> writing new code.

## 1. Install the engine

- **Unreal Engine 5.8** (5.8.3) via the Epic Games Launcher. Pin the
  exact version; record it here when verified: `UE 5.8.__ (to fill in)`.
- Enable the **Water plugin** (built-in) for the M1 vertical slice.
- Enable **PythonScriptPlugin** for the headless generator scripts in
  `Tools/EditorPython/`.

## 2. Install Blender

- **Blender** (4.x, LTS preferred) for the Nautilus re-export pipeline
  in `Blender/README.md`. Record the version used: `Blender __.__
  (to fill in)`.
- Install the FBX export defaults documented there; do not improvise
  scale (Blender metres → UE centimetres is the classic trap).

## 3. Plugins (verify each 5.8 build before buying)

1. **Oceanology** (Fab, ~$189 as of Nov 2026) — the ocean. Needed
   for M1.
2. **NWH Dynamic Water Physics 2** (Fab, ~$27.99 as of Nov 2026) —
   hydrodynamics. Verify a 5.8 build exists first. Needed for M2.
3. **Fluid Flux** — only if M1 shows the harbour shallows need it.
4. **Cesium for Unreal** (free, Fab/GitHub) — georeferencing. Needed
   for M2. Do **not** create a Cesium ion account for runtime
   streaming; the game ships offline tiles.

Add each plugin to the `.uproject` when installed (a commit of its own).

## 4. Unreal MCP (optional, for agent-assisted editing)

Epic's first-party **Unreal MCP** (UE 5.8+, experimental):

1. In the Plugin Browser enable **Unreal MCP** and **All Toolsets**.
2. The MCP server runs inside the editor at
   `http://127.0.0.1:8000/mcp` (loopback only — never expose the port;
   there is no authentication).
3. Toolset registries must be enabled or the server connects but does
   nothing.
4. Epic publishes MIT skills (`unreal-mcp`, `create-toolset`,
   `unreal-skill`) at `EpicGames/unreal-engine-skills-for-claude-code-plugin`.

Community alternatives (for 5.6/5.7, or if Epic's server is too rough):
EngineWire, UnrealMCP, qiqt/unreal-mcp — see `Tools/MCP/README.md`.
Treat MCP as an interactive aid; the headless Python scripts in
`Tools/EditorPython/` remain the reproducible source of truth for
project layout.

## 5. Open the project

```bash
# From a desktop clone, after the M0 orphan-cleanup in MIGRATION.md:
cd ColdWarSubSim
# Double-click ColdWarSubSim.uproject, or:
"<UE 5.8 install>/Engine/Binaries/Win64/UnrealEditor.exe" ColdWarSubSim.uproject
```

Expect first-open warnings: the skeleton references map paths that do
not exist yet (`/Game/Maps/...` in `DefaultEngine.ini`) and classes
with stub implementations. That is normal for M0 — record each warning
and fix or file it before moving to M1.

## 6. Geo-data tools (optional, M2)

- Install **GDAL** and **QGIS** (or Python + `rasterio`/`geopandas`)
  for the pipeline in `Tools/GeoPipeline/`.
- Download Natural Earth and GEBCO data to a folder **outside the
  repo**; the scripts document licences and URLs.
- Never commit raw GIS data.

## 7. Other tools mentioned in the 2015 project

The 2015 setup used Photoshop, GIMP, Krita, Audacity, ManicTime and
others. For the reboot, the required set is UE 5.8 + Blender + the
plugins above. Everything else is optional and per-contributor.
