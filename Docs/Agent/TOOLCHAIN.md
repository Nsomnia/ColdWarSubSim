# Toolchain & Autonomous Development Capabilities

> Verified on Linux host with **UE 5.9.0** (`/opt/unreal-engine`, CL 61469031),
> **Blender 5.3.1**, **Git LFS 3.8.1**, `rtk 1.4.0`, `gh 2.108.0`.
> Always state which of *build / headless commandlet / live editor / PIE / GUI*
> you actually ran, with engine version + exit code (TODO R1).

## 1. Engine build & headless verification

```bash
# Build the editor target (exit 0 required)
/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
  -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex 2>&1 | rtk err

# Reproducible project layout generator (idempotent, LFS-safe)
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -run=pythonscript -script="$PWD/Tools/EditorPython/GenerateProject.py" -unattended -nullrhi -AgentMode

# Automation tests (C++ plugin ColdWarSubSimTests)
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -execcmd="Automation RunTests ColdWarSubSim" -unattended -nullrhi -log

# Log triage
python3 /opt/unreal-engine/Engine/Extras/AgentTools/ue_log_digest.py ColdWarSubSim/Saved/Logs/ColdWarSubSim.log
```

`./Tools/launch_ue.sh [--mcp|--headless|--dry-run]` is the preferred launcher
(auto-detects engine, checks `EngineAssociation`, forwards extra args).
Note: launching the editor rewrites `Config/DefaultInput.ini` — revert churn unless
intentional (`M0-07`).

## 2. Live Unreal MCP (editor channel)

- Built-in UE 5.9 MCP server: `http://127.0.0.1:8000/mcp`, loopback only, no auth.
  Plugins `ModelContextProtocol` + `AllToolsets` enabled in `.uproject`.
- Tool-search mode exposes `list_toolsets`, `describe_toolsets`, `describe_tools`,
  `call_tool`; `PythonScriptingTools.execute_python` accepts
  `{"script": {"language": "Python", "content": "..."}}` and returns the **bare
  final expression** (not `return`).
- Health check: `python3 .agents/skills/unreal-5-9/scripts/uemcp.py info`
  and `python3 /opt/unreal-engine/Engine/Extras/AgentTools/mcp/mcp_smoke.py live --port 8000`.
- Detailed field lessons: `.agents/skills/unreal-5-9/SKILL.md` + `references/`,
  `Tools/MCP/README.md`. Key rules: end scripts with a JSON receipt,
  load-if-exists before create, label actors for prefix-wipe, check `get_game_world()`
  before editing during PIE, never stop play the owner started.
- After C++ changes on macOS: quit, build, relaunch (Linux allows Live Coding,
  but a clean rebuild + relaunch is still the reliable verification).

## 3. Live Blender MCP & reproducible asset builds

- Addon `mcp-for-blender` v2.7.0 at `~/.config/blender/5.3/scripts/addons/blender_mcp.py`;
  enable **Interface: MCP for Blender** in Preferences. TCP `localhost:9876` (no auth).
- Tools: `get_addon_status`, `get_scene_info`, `look`, `execute_blender_code`
  (full `bpy`; each snippet runs standalone — import `bpy` inside it).
- Reproducible source of truth: `./Tools/nautilus.sh {textures,build,renders,export,check,all}`
  and the scripts in `SourceAssets/Boats/USS_Nautilus_SSN571/Blender/`.
- **Contract:** Blender metres → UE centimetres (1 m = 100 UU); apply transforms;
  Forward −Z, Up Y; Face smoothing; `SM_*` one FBX per part/compartment;
  `UCX_*` convex collision; station sockets `Socket_<Station>`.
  See `Docs/Reference/Blender-UE5-Pipeline.md` and
  `Docs/Reference/Nautilus-Export-Checklist.md`.
- Verify a 1 m cube in UE before any new asset export; check bounds, not looks.

## 4. Other tools an agent should know

| Tool | Use |
|---|---|
| `rtk` (`~/.local/bin/rtk`) | Default compact wrapper: `rtk tree/ls/find/git/grep/err/test/log/gh`. Token-efficient. |
| `python3 AgentTools/Scripts/project-map.py` | One-screen text map of source/docs/tools (skips binaries & build output). |
| `gh` | GitHub search/issues/PRs; `Docs/Reference/External-Projects-Research.md` holds our reference register. |
| `opencode models` | List live models; `\| grep -i free` for free sub-agent options (`Docs/Agent/WORKFLOW.md` §3). |
| `git lfs` | All `.uasset/.umap/.fbx/.blend/.obj/.png/...` are LFS-tracked (`.gitattributes`); `git lfs install` once per clone. |
| `Tools/inventory_drop.py` | Hash + manifest dropped reference archives. |
| `Tools/GeoPipeline/` | Offline Natural Earth + GEBCO processing (raw GIS never in git). |
| `Docs/Agent/SKILLS.md` | Which skills to load for each job. |
| `.review/` | User playtest handoffs for completed tasks. |

## 5. Git & safety rules

- One task per branch, one concern per commit. `master` receives merges only when
  Derek says so. **Never push** `archive/2015-legacy-backup`, `archive/2015-legacy`,
  raw GIS, credentials, or purchased Fab/Oceanology/NWH/Cesium content.
- Retired files go to `Graveyard/` preserving relative path (never silent `git rm`).
- Keep `AGENTS.md`, `TODO.md`, `Docs/` and `Tools/EditorPython/GenerateProject.py`
  in sync with any interactive MCP layout change.
