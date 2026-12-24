#!/usr/bin/env python3
"""ColdWarSubSim skeleton generator — documentation stub.

The UE5 reboot skeleton in this repository was generated from a
build script (not committed) that wrote every file in this tree from
templates: docs, .uproject, Config, C++ boilerplate classes, CSV data
tables, Blender checklists and tool stubs.

This file is kept as the *record* of that generation approach and as
the place where the next generator lives. If the project layout needs
to change in a repeatable way:

1. Write the change as a generator here (a function that emits the
   files), not as a pile of hand edits.
2. Run it, review the diff, and commit generator + output together.
3. Keep the invariant: every generated file is plain UTF-8 text, no
   binaries, total tree under 8 MiB.

The deterministic, editor-side equivalent is
`Tools/EditorPython/GenerateProject.py`, which runs inside the Unreal
Editor (headless) and creates the folders, DataTables and stub
Blueprints that cannot be plain text.

Layout the generator emits (top level):
  README.md, MIGRATION.md, CONTRIBUTING.md
  Docs/            00-Vision .. 13-Setup-Guide, Glossary
  ColdWarSubSim/   .uproject, Config/, Source/, Content/
  Blender/         pipeline README + Nautilus export checklist
  Tools/           this file, GeoPipeline/, EditorPython/, MCP/
  Tests/           automation test plan
"""
