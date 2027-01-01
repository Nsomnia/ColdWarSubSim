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

- **Blender 5.3.1** installed on this host for the Nautilus pipeline in
  `Docs/Reference/Blender-UE5-Pipeline.md` and `SourceAssets/Boats/USS_Nautilus_SSN571/README.md`.
- Install the FBX export defaults documented there; do not improvise
  scale (Blender metres → UE centimetres is the classic trap).
- Verified headless scripts (Blender 5.3.1, 2026-12-24, exit 0):
  ```bash
  ./Tools/nautilus.sh all     # textures -> build -> renders -> export
  ./Tools/nautilus.sh check   # deliverables exist; 26 FBX, 9 renders
  ```
  Outputs under `SourceAssets/Boats/USS_Nautilus_SSN571/Export/`: LOD0 blend
  (26 meshes, 25,586 tris), 26 per-part FBX, LOD1 11,493 / LOD2 4,581 tris,
  13 convex `UCX_*` collision proxies.  `gen_textures.py` needs ImageMagick 7
  (`magick`); previews use EEVEE.  UE import is still unverified (M1 task).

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
   Verified live 2026-12-24 against Blender 5.3.1: `get_addon_status`,
   `get_scene_info`, `look`, `execute_blender_code` all worked on the built
   Nautilus scene.  Note Blender's `surface_render_method` only accepts
   `DITHERED`/`BLENDED` (materials stay opaque at Alpha=1); `execute_blender_code`
   snippets do not share imports — import `bpy`/`math` inside each snippet.
3. The MCP server command (`/usr/bin/uvx --python 3.11 mcp-for-blender`) is
   already configured for OpenCode/Claude/Codex/Antigravity/Kiro.

Treat MCP as an interactive aid; the headless Python scripts in
`Tools/EditorPython/` remain the reproducible source of truth for project layout.

## 5. Open the project

On this Linux host the easiest way is the project launcher helper:

```bash
./Tools/launch_ue.sh                 # open UE5 GUI editor with ColdWarSubSim.uproject
./Tools/launch_ue.sh --mcp           # same + built-in Unreal MCP on 127.0.0.1:8000
./Tools/launch_ue.sh --headless      # nullrhi/offscreen/AgentMode, no window
./Tools/launch_ue.sh --dry-run       # print engine version + command only
```

It auto-detects the engine at `/opt/unreal-engine` (override with
`UE_ROOT=/path/to/UnrealEngine`, pointed at either the engine root or its
`Engine/` directory), checks `EngineAssociation` against the engine version,
and forwards any extra arguments to `UnrealEditor`.  Notes for anyone coming
from UE4/Windows: on Linux there is no Epic Launcher project dialog — the
engine is a compiled install containing `Engine/Binaries/Linux/UnrealEditor`,
and Unreal refuses to run as root.  Quitting the GUI editor rewrites
`Config/DefaultInput.ini` with engine defaults; revert it with
`git checkout -- ColdWarSubSim/Config/DefaultInput.ini`.

Manual equivalent:

```bash
cd ColdWarSubSim
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor ColdWarSubSim.uproject
```

Before the first open, build the editor target and run the generator once.
It creates the `/Game/Maps`, `/Game/Blueprints` and `/Game/Data` assets:
folders, the CSV DataTables, stub Blueprints and empty `MainMenu`, `OpenOcean`
and `GrotonHarbour` map shells (`Transition` and `OpenOcean` already exist and
are left alone). Every step logs ok / skip / error and continues on failure;
map creation needs `LevelEditorSubsystem` and may not work in a `-nullrhi`
commandlet — if it fails, create the empty levels under `/Game/Maps` by hand.

```bash
/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
  -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -run=pythonscript -script="$PWD/Tools/EditorPython/GenerateProject.py" \
  -unattended -nullrhi -AgentMode
```

`DefaultEngine.ini` sets `GlobalDefaultGameMode=/Script/ColdWarSubSim.MainMenuGameMode`
and `GameInstanceClass=/Script/ColdWarSubSim.ColdWarGameInstance`; the startup map
stays `/Game/Maps/Transition` (the empty shell that exists), so pressing Play draws
the title screen even on a bare map. Point `EditorStartupMap`/`GameDefaultMap` at
`/Game/Maps/MainMenu` once the generator has created it.

The title screen (`UI/MainMenuHUD`, `AMainMenuGameMode`) is **written, not yet
compiled or run** — verify it on this host before relying on it. Controls:
Up/Down or W/S move, Enter/Space select, Left/Right or A/D change a setting,
Escape back; mouse hover and click also work. Settings: side (US Navy / Soviet
Navy), sea state 0–6, CRT filter. New Campaign logs
`ColdWarGameInstance: new campaign ...` and opens `/Game/Maps/GrotonHarbour`
when that map exists.

Expect first-open warnings until the generator has run: any map named in
`DefaultEngine.ini` that does not exist yet is reported. Record each warning
and fix or file it before moving to M1. Run `git lfs install` once per clone.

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

## 8. Archive branch and mobile/cloned-device setup

The `archive/2015-legacy` branch (37 commits, ~2 GB of mostly multimedia:
reference photos, Photoshop sources, BlendSwap model zips, Triton SDK
binaries, Unity packages) has been **removed from the remote** so that a
plain `git clone` downloads only `master` (~a few megabytes) instead of
~1.85 GiB. It is not needed to develop the UE5 reboot.

### Mobile / low-bandwidth clone (recommended)

With the archive branch gone, a plain clone already gets just `master`:

```bash
git clone <repo-url>
cd ColdWarSubSim
git lfs install
git lfs pull   # only if you need LFS-tracked binary assets
```

If you want an even leaner clone, use `--filter=blob:none --single-branch`.

### Packaged archive snapshot

A compressed tarball of the archive branch working tree (no `.git`, no
history) is saved at
`$HOME/Documents/coldwar-archive-2015-legacy.tar.zst` (1.7 GB, zstd).
This is the canonical place to get the legacy files. It was created
2026-12-25 from commit `2e5cfcd`.

### Safety net

A local backup branch `archive/2015-legacy-backup` tracks the original
`origin/archive/2015-legacy` (`2e5cfcd`) on this host only — do not push
it. Restore legacy files from the tarball or this branch for reference
reads only.
