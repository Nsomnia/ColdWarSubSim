# AgentTools — repo-level helpers for LLM agents

| Script | Purpose |
|---|---|
| `Scripts/project-map.py` | One-screen, token-cheap map of source/docs/tools (skips binaries, build output, local-only folders). Run from repo root: `python3 AgentTools/Scripts/project-map.py`. |

Keep reusable automation here; asset-specific scripts belong with their asset
in `SourceAssets/`, and UE editor layout generation belongs in
`Tools/EditorPython/GenerateProject.py`.
