# ColdWarSubSim — AI Agent TODO / Status

> Maintained by agents. Keep this file short, factual, and current.
> Last updated: 2026-12-23 (after legacy cleanup, harness setup, first Linux headless build).

## Current state (verified vs. unverified)

**Verified on this Linux host (2026-12-23):**
- `master` is now a clean UE5-only tree (orphan history): no 2015 legacy folders.
  The complete 2015 project remains untouched on `origin/archive/2015-legacy` (`2e5cfcd`).
- Engine on host: `/opt/unreal-engine` — **Unreal Engine 5.9.0** (CL 61469031).
  `.uproject` is set to `EngineAssociation: "5.9"` to match the installed engine.
- Editor target builds clean: `ColdWarSubSimEditor Linux Development` → exit 0, `Result: Succeeded`.
- Headless Python commandlet (`-run=pythonscript -script=Tools/EditorPython/GenerateProject.py -unattended -nullrhi`)
  loads the `ColdWarSubSim` module ("ColdWarSubSim module starting up.") — the stub currently raises
  `NotImplementedError` by design, see below.
- Blender 5.3.1 installed; `mcp-for-blender` addon installed to
  `~/.config/blender/5.3/scripts/addons/blender_mcp.py`; OpenCode connects to the Blender MCP server (`connected`).
- `git-lfs` 3.8.1 installed to `~/.local/bin/git-lfs` (not yet `git lfs install`-ed per repo; do it on desktop).

**NOT yet verified / needs a human:**
- **GUI editor first-open** (`UnrealEditor ColdWarSubSim.uproject`) has not been done on a desktop with a display —
  only `-nullrhi` commandlet and `-version` headless runs. Expected warnings: missing `/Game/Maps/GrotonHarbour` and
  `/Game/Maps/Transition` maps referenced in `Config/DefaultEngine.ini`.
- **Unreal MCP live connection**: editor must be running with the built-in MCP server listening on
  `http://127.0.0.1:8000/mcp` (auto-starts by default on 5.9). The OpenCode `unreal-mcp` server is configured and
  will connect once the editor is open. Test with `python3 .agents/skills/unreal-5-9/scripts/uemcp.py info`.
- **Blender live addon enabled**: the addon file is installed, but Blender must be opened once and
  **Interface: MCP for Blender** enabled in Preferences → Add-ons. `uvx mcp-for-blender` is running from OpenCode
  config, but until the addon is enabled in Blender the socket on `localhost:9876` is not listening.
- **Marketplace plugins** (Oceanology, NWH DWP2, Fluid Flux, Cesium): not purchased/installed. Human decision needed
  before M1/M2 (see `Docs/09-Tech-Stack.md`). Do not add to `.uproject` until installed and verified for 5.9.

## What is done (repo/harness)

- Legacy 2015 folders removed from `master` history; `master` force-pushed clean (2026-12-23).
- Skeleton C++ compiles on UE 5.9 Linux (fixes committed: include paths, `AIModule`/`NavigationSystem` deps,
  generated header includes, shadowed `bShowDebugInfo` renamed, widget constructors, UPROPERTY initializers,
  valid 32-char `ProjectID`, `.uproject` plugins).
- Unified `.uproject` plugins enabled: `Water`, `PythonScriptPlugin`, `EditorScriptingUtilities`,
  `ModelContextProtocol`, `AllToolsets`; `AndroidFileServer` disabled (it was rewriting `DefaultEngine.ini` on launch).
- Agent harness files added: `AGENTS.md` (updated), `opencode.json`, `.mcp.json`, `.agents/mcp_config.json`,
  `.codex/config.toml`, `.kiro/settings/mcp.json`, skills in `.agents/skills/` + `.claude/skills/`
  (Epic official `unreal-mcp`/`unreal-skill`/`create-toolset` + `chongdashu/unreal-5-9` field guide + UE 5.9 engine
  AgentTools skills references).
- Post-migration docs updated (`README.md`, `AGENTS.md`, `MIGRATION.md`, `Docs/12-Roadmap.md`, `Docs/13-Setup-Guide.md`).

## Next tasks (in order)

### M0 — Desktop verification (finish)
- [ ] Open `ColdWarSubSim/ColdWarSubSim.uproject` in the UE 5.9 editor (Linux here, or Windows if preferred).
      Record exact engine version + every first-open warning in `Docs/13-Setup-Guide.md`.
- [ ] Fix `DefaultEngine.ini` startup maps (currently point at `/Game/Maps/GrotonHarbour` which does not exist).
      Create a minimal `/Game/Maps/Transition` or temporary empty map in the editor, save, commit via LFS.
- [ ] Enable Unreal MCP auto-start and verify `list_toolsets` / `execute_python` from OpenCode (or run the editor
      with `-ModelContextProtocolStartServer`). Keep port 8000 loopback-only.
- [ ] Enable the Blender addon (`Interface: MCP for Blender`) once; verify `get_scene_info` works.
- [ ] `git lfs install` on each developer clone (binary assets `.uasset/.umap/.fbx/.blend/...` are LFS-tracked).

### M1 — Harbour vertical slice
- [ ] Implement `Tools/EditorPython/GenerateProject.py` against the 5.9 `unreal` Python API:
      create `/Game/Maps`, `/Game/Blueprints`, `/Game/Data`, `/Game/Materials`, `/Game/Geo`, `/Game/Audio`;
      convert `Content/Data/*.csv` into DataTable assets (define USTRUCT rows for each table — currently only
      `FMissionData`, `FNavalBaseData`, `FCrewMember` exist, and they do not yet match the CSV column names/order);
      create stub Blueprints (see `Content/Blueprints/README.md`).
      Run headless: `/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd ColdWarSubSim/ColdWarSubSim.uproject
      -run=pythonscript -script=$PWD/Tools/EditorPython/GenerateProject.py -unattended -nullrhi -AgentMode`.
- [ ] Create `GrotonHarbour` map shell + `Transition` map through the generator.
- [ ] Build Oceanology / NWH / Cesium decisions: human must buy/install (see `Docs/13-Setup-Guide.md`).
- [ ] Re-export Nautilus from `.blend` on `archive/2015-legacy` (follow `Blender/Nautilus/EXPORT-CHECKLIST.md`);
      never edit the archive branch. Use Blender MCP or `bpy` headless scripts; keep output under `ColdWarSubSim/Content/`
      via Git LFS (or import via editor and commit LFS pointers).
- [ ] Walkable control room greybox; Helm/Dive stations operable; dive/surface/depth-keep.

### M2–M4
See `Docs/12-Roadmap.md`. Do not start M2 until M1 exit criteria pass on a desktop.

## Open human decisions / installs
1. **UE version**: repo originally targeted 5.8; host has **5.9.0**. Confirm keeping 5.9 (recommended; `.uproject`
   already updated), or install 5.8.3 and set `EngineAssociation: "5.8"`.
2. **Oceanology (~$189)**, **NWH Dynamic Water Physics 2 (~$28)**, **Fluid Flux**, **Cesium for Unreal (free)**:
   purchase/install decision belongs to Derek. Add each to `.uproject` only after verifying a 5.9 build.
3. **Git LFS**: installed locally at `~/.local/bin/git-lfs`; run `git lfs install` once per clone and ensure
   `git push` pushes LFS objects.
4. **Geo tools (optional, M2)**: GDAL, QGIS, Python `rasterio`/`geopandas` (outside the repo; raw data never committed).

## MCP / harness quick reference (see `Tools/MCP/README.md` for full notes)
- **Unreal Editor MCP (built-in, UE 5.9 Experimental)**: plugin `ModelContextProtocol` + `AllToolsets` (enabled in
  `.uproject`). Server: `http://127.0.0.1:8000/mcp` (loopback only, no auth). Auto-start is on by default in 5.9;
  override in `ColdWarSubSim/Saved/Config/LinuxEditor/EditorPerProjectUserSettings.ini` under
  `[/Script/ModelContextProtocol.ModelContextProtocolSettings]` (note: 5.9 uses this class path; Epic's older
  skill doc's `ModelContextProtocolEngine` path is stale). Tool-search mode returns 4 meta-tools
  (`list_toolsets`, `describe_toolsets`, `describe_tools`, `call_tool`) — discover then call.
  Alternative community servers: **EngineWire** (ChiR24/Unreal_mcp, MIT, UE 5.0–5.9, token auth, port 3000),
  IvanMurzak/Unreal-MCP, aadeshrao123/Unreal-MCP.
- **Blender MCP**: **ahujasid/mcp-for-blender** (v2.7.0, GPL-3.0; formerly blender-mcp). Installed addon:
  `~/.config/blender/5.3/scripts/addons/blender_mcp.py`; server command: `/usr/bin/uvx --python 3.11 mcp-for-blender`;
  addon socket: `localhost:9876` (no auth — loopback only). Enable `Interface: MCP for Blender` in Blender UI once.
  `look`/render tools need a GUI Blender. Alternatives: `EL4CTEO/rust-blender-mcp`, `seehiong/blender-mcp-bridge`.
- **Skills**: `.agents/skills/` is canonical (copied to `.claude/skills/` for Claude Code
  compatibility): `unreal-mcp`, `unreal-skill`, `create-toolset` (Epic Games, MIT) and `unreal-5-9`
  (chongdashu/unreal-5.9-skill, MIT). Engine-bundled AgentTools skills/scripts live at
  `/opt/unreal-engine/Engine/Extras/AgentTools/` (`ue_log_digest.py`, `ue_crash_triage.py`, `mcp_smoke.py`, etc.).

## Verified headless commands (Linux, this host)
```bash
# Build editor target
/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
  -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex

# Run a Python script in a one-shot commandlet (no window)
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -run=pythonscript -script="$PWD/Tools/EditorPython/GenerateProject.py" -unattended -nullrhi -AgentMode

# Triage logs
python3 /opt/unreal-engine/Engine/Extras/AgentTools/ue_log_digest.py ColdWarSubSim/Saved/Logs/ColdWarSubSim.log
```

## Pitfalls / rules
- Never commit purchased assets, raw GIS data, credentials, or editor binaries (`Binaries/`, `Intermediate/`, `Saved/`,
  `DerivedDataCache/` are git-ignored).
- Never edit or push to `archive/2015-legacy`.
- Keep docs and `Tools/EditorPython/GenerateProject.py` in sync with editor/MCP changes.
- Do not claim "verified" from a file listing or a successful commandlet alone; state engine version, exit code,
  log result, and whether the GUI editor was opened.
