# Skills index — load the right one for the job

Canonical harness skills live in `.agents/skills/` and are mirrored to
`.claude/skills/` for Claude Code. Adding a skill? Add it to `.agents/skills/`,
mirror it, and register it here.

| Skill | Load when |
|---|---|
| `coldwarsubsim-dev` | **Always** — project workflow, build/headless commands, log triage, Git LFS, Blender→UE contract. |
| `unreal-5-9` | Any agentic UE 5.9 session: MCP channel, `execute_python`, PIE, captures, HUD/input, materials, sound, packaging. Field lessons + `references/` + `scripts/uemcp.py`. |
| `unreal-mcp` | Discovering/calling built-in UE MCP toolsets, registering or extending tools. |
| `create-toolset` | Authoring/extending a C++ or Python `*Tools` class registered with `ToolsetRegistry`. |
| `unreal-skill` | Creating/editing an in-editor UE Agent Skill (`SKILL.md` inside a UE plugin). |

## Custom skills to add as the game grows

Agents may create task-specific skills under `.agents/skills/` when a repeatable
workflow emerges (e.g. `nautilus-interior`, `naval-data-entry`, `ue-map-authoring`,
`sonar-tuning`, `playtest-harness`). Keep each skill short, actionable, and
point at plain-text files in `Docs/` / `ColdWarSubSim/Content/Data/` as the
source of truth. Retire obsolete skills to `Graveyard/.agents/skills/<name>/`
rather than deleting them.
