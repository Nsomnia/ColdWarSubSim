# 13 — Setup Guide

> **Verification note (2026-12-23).** The `ColdWarSubSimEditor` target
> now compiles cleanly and the module loads via a headless Python
> commandlet on Linux with UE 5.9.0 (`/opt/unreal-engine`). The GUI
> editor has NOT yet been opened on a desktop; that is the remaining
> M0 step (see `TODO.md`). Expect missing-map warnings until M1.

## 1. Install the engine

- **Unreal Engine 5.9** (5.9.0 tested on this Linux host at `/opt/unreal-engine`,
  CL 61469031). The skeleton was originally authored for 5.8; confirm 5.9
  with Derek or install 5.8.3 and set `EngineAssociation: "5.8"`.
- Enabled in `.uproject`: **Water** (built-in) for the M1 vertical slice;
  **PythonScriptPlugin** for the headless generator scripts in
  `Tools/EditorPython/`; **EditorScriptingUtilities**, **ModelContextProtocol**,
  **AllToolsets** for the built-in Unreal MCP; `AndroidFileServer` disabled.

## 2. Install Blender

- **Blender 5.3.1** installed on this host for the Nautilus re-export
  pipeline in `Blender/README.md`.
- Install the FBX export defaults documented there; do not improvise
  scale (Blender metres → UE centimetres is the classic trap).

## 3. Plugins (verify each 5.9 build before buying)

1. **Oceanology** (Fab, ~$189 as of Nov 2026) — the ocean. Needed
   for M1.
2. **NWH Dynamic Water Physics 2** (Fab, ~$27.99 as of Nov 2026) —
   hydrodynamics. Verify a 5.9 build exists first. Needed for M2.
3. **Fluid Flux** — only if M1 shows the harbour shallows need it.
4. **Cesium for Unreal** (free, Fab/GitHub) — georeferencing. Needed
   for M2. Do **not** create a Cesium ion account for runtime
   streaming; the game ships offline tiles.

Add each plugin to the `.uproject` when installed (a commit of its own).

## 4. Unreal MCP and Blender MCP (for agent-assisted editing)

Harness configs are already committed (`opencode.json`, `.mcp.json`,
`.agents/mcp_config.json`, `.codex/config.toml`, `.kiro/settings/mcp.json`)
and skills are vendored under `.agents/skills/` (mirrored to `.claude/skills`
for Claude Code).

**Unreal MCP** (Epic first-party, built into UE 5.9 as experimental):
1. `ModelContextProtocol` and `AllToolsets` are already enabled in the `.uproject`.
2. The server runs at `http://127.0.0.1:8000/mcp` (loopback only, no auth;
   never expose the port). Auto-starts by default in 5.9; override via
   `-ModelContextProtocolStartServer` / `-ModelContextProtocolPort=<port>` or
   `ColdWarSubSim/Saved/Config/LinuxEditor/EditorPerProjectUserSettings.ini`.
3. Tool-search mode exposes 4 meta-tools (`list_toolsets`, `describe_toolsets`,
   `describe_tools`, `call_tool`). Verified headless on 2026-12-23:
   `mcp_smoke.py live --port 8000` PASS; test a live editor with
   `python3 .agents/skills/unreal-5-9/scripts/uemcp.py info`.
4. Community alternatives: EngineWire (`ChiR24/Unreal_mcp`), IvanMurzak/Unreal-MCP,
   aadeshrao123/Unreal-MCP — see `Tools/MCP/README.md`.

**Blender MCP** (`ahujasid/mcp-for-blender`):
1. The addon is installed at `~/.config/blender/5.3/scripts/addons/blender_mcp.py`.
2. Open Blender → Preferences → Add-ons → enable **Interface: MCP for Blender**.
   The addon listens on `localhost:9876` (no auth — loopback only).
3. The MCP server command (`/usr/bin/uvx --python 3.11 mcp-for-blender`) is
   already configured for OpenCode/Claude/Codex/Antigravity/Kiro.

Treat MCP as an interactive aid; the headless Python scripts in
`Tools/EditorPython/` remain the reproducible source of truth for project layout.

## 5. Open the project

1. Build the editor target, then run the generator once. It creates the
   `/Game/Maps`, `/Game/Blueprints` and `/Game/Data` assets: folders, the
   CSV DataTables, stub Blueprints and empty `MainMenu`, `Transition` and
   `GrotonHarbour` map shells. Every step logs ok / skip / error and
   continues on failure; map creation needs `LevelEditorSubsystem` and may
   not work in a `-nullrhi` commandlet — if it fails, create the three
   empty levels under `/Game/Maps` by hand.

   ```bash
   /opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
     -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex
   /opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
     -run=pythonscript -script="$PWD/Tools/EditorPython/GenerateProject.py" \
     -unattended -nullrhi -AgentMode
   ```
2. Open the project in the editor and press Play. `DefaultEngine.ini` sets
   `GlobalDefaultGameMode=/Script/ColdWarSubSim.MainMenuGameMode` and
   `EditorStartupMap` / `GameDefaultMap` to `/Game/Maps/MainMenu`, so the
   title screen should appear (drawn on the HUD, no assets needed):

   ```bash
   cd ColdWarSubSim
   /opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor ColdWarSubSim.uproject
   ```

   Title screen controls: Up/Down or W/S move, Enter/Space select,
   Left/Right or A/D change a setting, Escape back; mouse hover and click
   also work. Settings: side (US Navy / Soviet Navy), sea state 0–6, CRT
   filter. New Campaign logs `ColdWarGameInstance: new campaign ...` and
   opens `/Game/Maps/GrotonHarbour` when that map exists.

Expect first-open warnings until the generator has run: the maps in
`DefaultEngine.ini` do not exist before it. Record each warning and fix
or file it before moving to M1. Run `git lfs install` once per clone.

## 6. Geo-data tools (optional, M2)

- Install **GDAL** and **QGIS** (or Python + `rasterio`/`geopandas`)
  for the pipeline in `Tools/GeoPipeline/`.
- Download Natural Earth and GEBCO data to a folder **outside the
  repo**; the scripts document licences and URLs.
- Never commit raw GIS data.

## 7. Other tools mentioned in the 2015 project

The 2015 setup used Photoshop, GIMP, Krita, Audacity, ManicTime and
others. For the reboot, the required set is UE 5.9 + Blender + the
plugins above. Everything else is optional and per-contributor.
