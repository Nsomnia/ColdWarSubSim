# Unreal & Blender MCP — agent-assisted editing

Status as of 2026-12-24: harness files are configured in the repo root
(`opencode.json`, `.mcp.json`, `.agents/mcp_config.json`, `.codex/config.toml`,
`.kiro/settings/mcp.json`) and skills are in `.agents/skills/` (mirrored to
`.claude/skills` for Claude Code). The Blender addon is installed and was
verified live on 2026-12-24 (Blender 5.3.1, addon socket `localhost:9876`):
`get_addon_status`, `get_scene_info`, `look` and `execute_blender_code` all
worked against the built Nautilus exterior.

**Live Unreal MCP verified 2026-12-24 (`M0-04`)** against the running GUI
editor on this host — UE `5.9.0-61469031+++UE5+Release-5.9`, project
`ColdWarSubSim`, PID 1773961 (instance `01a2a8a3-5e93-72e6-ab14-3c843f5b22f3`):
- `list_toolsets` → 92 toolsets (EditorToolset, BlueprintToolsets, Python
  scripting, Sequencer, UMG, Niagara, Input, Slate, AutomationTest, etc.).
- Read-only `PythonScriptingTools.execute_python`: empty `/Game` asset
  registry (0 assets), editor world `/Temp/Untitled_0.Untitled`, 0 actors;
  C++ module classes visible in the live editor's `unreal` module
  (`GeoCoordinateSubsystem`, `GeodeticPosition`, `OceanManager`,
  `WorldOriginManager`, `BathymetryService`, `SubmarinePawn`,
  `NautilusPawn`, `HelmStation`, `DiveStation`, `DetectionModel`, …).
- Harmless mutation: spawned `TargetPoint` `MCP_SmokeTest_Marker` at
  (0, 0, 100); created and deleted `/Game/MCP_SmokeTest` via
  `EditorAssetLibrary` (returned True); destroyed the actor — 0 actors left.
- Log digest of `ColdWarSubSim/Saved/Logs/ColdWarSubSim.log`: 1 error
  (`LogObj: import failed for ProjectID` in `GeneralProjectSettings`) and
  the known missing map warning (`Content/Maps/GrotonHarbour.umap`) — see
  `M0-02`; no MCP/toolset errors.
- Note: `execute_python` takes a code block object
  (`{"script": {"language": "Python", "content": "..."}}`) and uses a bare
  final expression for its return value (not `return`).

## Epic's first-party Unreal MCP (UE 5.8+, experimental; local engine is 5.9.0)

- Plugins `ModelContextProtocol` and `AllToolsets` are enabled in
  `ColdWarSubSim/ColdWarSubSim.uproject` (macros/toolsets live in
  `Engine/Plugins/Experimental/Toolsets/*`; `AllToolsets` pulls ~40 of them).
- The MCP server runs inside the editor at `http://127.0.0.1:8000/mcp` —
  **loopback only, no authentication. Never expose the port.** Origin
  validation allows only localhost/127.0.0.1/[::1].
- In UE 5.9 the settings class is
  `/Script/ModelContextProtocol.ModelContextProtocolSettings` (older 5.8
  docs say `ModelContextProtocolEngine...` — a CoreRedirect keeps the old
  name working, but write the 5.9 name). Engine default
  `BaseEditorPerProjectUserSettings.ini` sets `bAutoStartServer=True`.
  Override per-user in
  `ColdWarSubSim/Saved/Config/LinuxEditor/EditorPerProjectUserSettings.ini`:
  ```ini
  [/Script/ModelContextProtocol.ModelContextProtocolSettings]
  bAutoStartServer=True
  ServerPortNumber=8000
  ServerUrlPath=/mcp
  bEnableToolSearch=True
  ```
  CLI override: `-ModelContextProtocolStartServer` (and
  `-ModelContextProtocolPort=<port>`). Console commands:
  `ModelContextProtocol.StartServer [port]`, `.StopServer`, `.RefreshTools`,
  `.DumpState`, `.GenerateClientConfig <ClaudeCode|Cursor|VSCode|Gemini|Codex|All>`.
- Tool-search mode (default `bEnableToolSearch=True`) exposes only 4
  meta-tools: `list_toolsets`, `describe_toolsets`, `describe_tools`,
  `call_tool`. Discover then dispatch. Set `bEnableToolSearch=False` to
  register every tool natively (large context cost).
- Project instructions sent to MCP clients: `UModelContextProtocolProjectSettings.Instructions`
  in `ColdWarSubSim/Config/DefaultGame.ini` under
  `[/Script/ModelContextProtocol.ModelContextProtocolProjectSettings]`.
- Safety: `ProgrammaticToolset.execute_tool_script` / `execute_python` runs
  arbitrary Python in the editor. Commit before MCP sessions, keep port
  loopback-only, and check the real return value + log.
- Epic publishes MIT skills (`unreal-mcp`, `create-toolset`, `unreal-skill`)
  at `EpicGames/unreal-engine-skills-for-claude-code-plugin` (vendored in
  `.agents/skills/` with its LICENSE). Field guide and helper scripts:
  `chongdashu/unreal-5.9-skill` (MIT; vendored as `.agents/skills/unreal-5-9`
  incl. `scripts/uemcp.py`, `ue_wait.sh`, `ue_relaunch.sh`).
- Local test helper:
  `python3 .agents/skills/unreal-5-9/scripts/uemcp.py info` (with editor open)
  and `/opt/unreal-engine/Engine/Extras/AgentTools/mcp/mcp_smoke.py live --port 8000`.

## Community UE MCP alternatives (if the built-in server is too rough)

- **EngineWire** (`ChiR24/Unreal_mcp`, MIT, 0.6.x, UE 5.0–5.9, ~1.1k stars,
  active Dec 2026): C++ editor plugin + HTTP MCP on `http://127.0.0.1:3000/mcp`,
  token-protected (`<Project>/Saved/MCP/capability-token`), npm relay
  `npx -y unreal-engine-mcp-server`, Fab + GitHub release zip to
  `ColdWarSubSim/Plugins/EngineWire/`. Broadest maintained third-party option.
- **IvanMurzak/Unreal-MCP** (Apache-2.0, C++ plugin + .NET bridge + `unreal-cli`).
- **aadeshrao123/Unreal-MCP** (MPL-2.0; community edition in maintenance, Pro maintained).
- **qiqt/unreal-mcp** (UE 5.6/5.8, minimal).
- Old/stale or discontinued — do not use: `flopperam/unreal-engine-mcp`
  (now commercial Aura), `chongdashu/unreal-mcp` (stale since Apr 2025),
  `kvick-games/UnrealMCP` (stale 2025).

## Blender MCP

- Primary: **`ahujasid/mcp-for-blender`** (v2.7.0, GPL-3.0; formerly
  `ahujasid/blender-mcp`), ~40.9k stars, active Dec 2026. Addon installs to
  `~/.config/blender/5.3/scripts/addons/blender_mcp.py` via
  `uvx mcp-for-blender install-addon`; enable **Interface: MCP for Blender**
  in Blender Preferences → Add-ons once. Server command:
  `/usr/bin/uvx --python 3.11 mcp-for-blender` (stdio MCP); addon connects
  over a local TCP socket on `localhost:9876` (no auth/encryption — never
  bind `0.0.0.0`). Telemetry disabled via `DISABLE_TELEMETRY=true`.
- Capabilities: `execute_blender_code` (full bpy), `get_scene_info`, `look`
  (viewport/camera renders), asset search/import, generation services;
  FBX export is done via `bpy.ops.export_scene.fbx` in `execute_blender_code`.
  `look`/render needs GUI Blender.
- Verified live 2026-12-24 (Blender 5.3.1): `get_addon_status` /
  `get_scene_info` / `look` / `execute_blender_code` worked on the Nautilus
  exterior scene (29 objects, 25 meshes before the CasingPorts addition).
  Practical notes: `look` images can lag ~1–2 s; each
  `execute_blender_code` snippet runs standalone — import `bpy`/`math`
  inside it; Blender 5.3 `surface_render_method` accepts only
  `DITHERED`/`BLENDED`; `get_scene_info` `fields` accepts `location,
  rotation, scale, size, ground, parent, details, materials, modifiers,
  animation, hidden, children, topology, weights, settings`.
- Reproducible (non-MCP) path for the Nautilus asset:
  `./Tools/nautilus.sh all` (headless Blender 5.3.1 scripts in
  `SourceAssets/Boats/USS_Nautilus_SSN571/Blender/`).
- Security: `BLENDER_MCP_SAFE_MODE=1` blocks file/network/subprocess code
  (use only if desired; it restricts FBX export).
- Alternatives (metadata checked Dec 2026, not vetted end-to-end):
  `EL4CTEO/rust-blender-mcp` (Apache-2.0, fast), `seehiong/blender-mcp-bridge`
  (MIT, 93 tools), `bpy-dev/blender-mcp` (GPL-3.0, standalone bpy mode),
  `ProfRino/Blender-MCP-Assembly-Skill` (agent skill for geometry reliability).

## Rule

MCP is for *interactive* work. The reproducible source of truth for
project layout is the headless Editor Python generator
(`Tools/EditorPython/GenerateProject.py`) plus the plain-text files in
this repo. If MCP work changes the layout, port the change back into
the generator — do not let the editor be the only copy of a decision.
