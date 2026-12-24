# Unreal MCP — agent-assisted editing

## Epic's first-party Unreal MCP (UE 5.8+, experimental)

- Enable **Unreal MCP** and **All Toolsets** in the Plugin Browser.
- The MCP server runs inside the editor at
  `http://127.0.0.1:8000/mcp` — **loopback only, no authentication.
  Never expose the port.**
- Toolset registries must be enabled or the server connects but does
  nothing.
- ~830 tools in 52 toolsets on a verified 5.8.3 install (actors,
  assets, Blueprints, materials, meshes, Niagara, PCG, physics, GAS,
  StateTree, behaviour trees, UMG, Sequencer, automation tests,
  editor logs).
- Epic publishes MIT skills (`unreal-mcp`, `create-toolset`,
  `unreal-skill`) at
  `EpicGames/unreal-engine-skills-for-claude-code-plugin`.
- Status is experimental: "many features are still under development
  and APIs may change". UE 5.9 docs describe auto-start by default;
  that does **not** apply to 5.8.

## Community alternatives

- **EngineWire** (chir24/unreal_mcp, 0.6.0, 400+ capabilities,
  UE 5.0–5.8, token-protected, Fab + npm).
- **UnrealMCP** (aadeshrao123, MIT, 288 commands; community edition
  now in maintenance, Pro is the maintained build).
- **qiqt/unreal-mcp** (UE 5.6/5.8, token-efficient Blueprint
  reading/editing, created Sep 2026).

All are younger and less verified than Epic's own server on 5.8.

## Rule

MCP is for *interactive* work. The reproducible source of truth for
project layout is the headless Editor Python generator
(`Tools/EditorPython/GenerateProject.py`) plus the plain-text files in
this repo. If MCP work changes the layout, port the change back into
the generator — do not let the editor be the only copy of a decision.
