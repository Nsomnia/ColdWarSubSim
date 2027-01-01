---
name: coldwarsubsim-dev
description: "Project-specific development workflow for ColdWarSubSim: Linux UE 5.9 build/headless commands, log triage, git LFS, agent rules, and Blender-to-UE pipeline contract. Use when building, running, committing, importing assets, or otherwise changing this repository."
---

# ColdWarSubSim — project workflow

## Ground rules

- Read `AGENTS.md` and `TODO.md` first, then `Docs/Agent/WORKFLOW.md` and
  `Docs/Agent/TOOLCHAIN.md`; design lives in `Docs/`, map in
  `Docs/Reference/REPO-MAP.md`.
- Use `rtk` for token-efficient CLI output (`rtk tree`, `rtk git status`,
  `rtk err`, `rtk log`, `rtk grep`). Sub-agents may run on free models from
  `opencode models | grep -i free`. Removed files go to `Graveyard/`, and
  user-testable completions get a card in `.review/` (AGENTS.md §§1–3).
- `master` is a clean UE5-only tree. The 2015 content lives only on
  `archive/2015-legacy` (`2e5cfcd`) / local backup branch — never edit or push.
- Do not commit binaries you did not create in the editor, raw GIS data,
  purchased marketplace assets, or credentials. Binary assets (`.uasset`,
  `.umap`, `.fbx`, `.blend`, images, audio, ...) go through Git LFS —
  run `git lfs install` once per clone (binary is in `~/.local/bin/git-lfs`
  on the Linux host if PATH misses it).
- C++ boilerplate style: purpose comment on each class, inline-initialize
  every scalar `UPROPERTY`, stub bodies log a TODO via `UE_LOG`.
- Reproducible layout changes belong in `Tools/EditorPython/GenerateProject.py`,
  not only in an interactive editor session.

## Linux host commands (UE 5.9.0 at /opt/unreal-engine)

```bash
# Build the editor target (run from the repo root)
/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
  -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex

# Headless Python commandlet (no window, no RHI)
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -run=pythonscript -script="$PWD/Tools/EditorPython/GenerateProject.py" \
  -unattended -nullrhi -AgentMode -stdout -FullStdOutLogOutput

# Log triage (first error + counts)
python3 /opt/unreal-engine/Engine/Extras/AgentTools/ue_log_digest.py ColdWarSubSim/Saved/Logs/ColdWarSubSim.log
```

- Pass absolute paths to `-script=`. `-AgentMode` implies unattended/nosplash;
  add `-ExitTimeout=<s>` and `-NoProgressTimeout=<s>` for long runs.
- Exit code is the authority; also check the log for `LogClass: Error`,
  `LogPython: Error`, `Fatal error`, and unexpected warnings. Say which
  check you actually ran and what it returned.
- The commandlet prints JSON-lines to stdout with `-stdout -FullStdOutLogOutput`;
  `grep` it as text only after `tr -d '\000'` if it looks binary.

## Live editor / MCP (when the GUI editor is running)

- Built-in Unreal MCP (`ModelContextProtocol` + `AllToolsets` enabled):
  `http://127.0.0.1:8000/mcp`, loopback only. Tool-search returns
  `list_toolsets`, `describe_toolsets`, `describe_tools`, `call_tool`.
- Helper: `python3 .agents/skills/unreal-5-9/scripts/uemcp.py info`
  (see that skill's references for full MCP workflow).
- Blender MCP (`mcp-for-blender`): `execute_blender_code` runs `bpy`;
  addon socket is `localhost:9876`; enable "Interface: MCP for Blender"
  in Blender preferences once. See `.agents/skills/unreal-5-9` and
  `Tools/MCP/README.md` for details.

## Blender → UE5 contract (see `Docs/Reference/Blender-UE5-Pipeline.md`)

- Blender metres → Unreal centimetres: 1 m = 100 UE units. Verify a 1 m
  cube before exporting; Nautilus is 97.5 m long.
- Export settings: Apply transforms; Forward -Z, Up Y; Face smoothing;
  one FBX per compartment; names `SM_Nautilus_<Compartment>` etc.;
  station sockets `Socket_<Station>`; simple collision boxes in editor,
  not high-poly collision.
- Source `.blend` files are on `archive/2015-legacy` under
  `.blend Files/USS Nautilus/`; follow
  `Docs/Reference/Nautilus-Export-Checklist.md`. Never edit the archive branch.
- Current hero exterior source asset:
  `SourceAssets/Boats/USS_Nautilus_SSN571/` (procedural, headless Blender
  5.3.1).  Build/verify with `./Tools/nautilus.sh {all,check}`; outputs in
  `Export/` (LOD0 blend, 26 FBX, LOD1/2, collision OBJ) and `Renders/`.
  Reference images live in git-ignored `Reference/OperationTrident/`.
  Verified headless only — UE 5.9 import is still a TODO.
