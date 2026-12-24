# CLAUDE.md

Project instructions for Claude Code live in [`AGENTS.md`](AGENTS.md) (read it first) and
[`TODO.md`](TODO.md) (current verified state and next tasks). Project skills are in
[`.claude/skills/`](.claude/skills/) (`coldwarsubsim-dev`, `unreal-mcp`, `unreal-5-9`,
`unreal-skill`, `create-toolset`). MCP servers are configured in `.mcp.json` at the repo root:
`unreal-mcp` (http://127.0.0.1:8000/mcp, needs the UE 5.9 editor running) and `blender`
(stdio `uvx --python 3.11 mcp-for-blender`, needs the Blender "MCP for Blender" addon enabled).
