# 08 — Modding

## Principle

If it can be a data row, it is a data row. If it can be a mission
script, it is a mission script. C++ is for systems, not for content.

## What is data

- Ships, submarines, aircraft, weapons, batteries, bases, missions:
  the CSV tables in `ColdWarSubSim/Content/Data/`. A modder adds a
  boat by adding rows, not by recompiling.
- Tech gating: date ranges in data (see `Docs/01-Story-Campaign.md`).
- Campaign events, patrol assignments and convoys: mission data with
  triggers and outcomes.
- Crew names, ranks, portraits: data.

## What is script

Missions and campaign events are scripted in a mission format
(to be specified in M3 — see `Docs/12-Roadmap.md`). The 2015 design
proposed a Python or Lua interpreter, in the spirit of Kerbal Space
Program's modding. In UE5 the practical options are:

1. **Data-driven missions** (launch): mission graphs in data assets,
   no scripting language at all.
2. **Editor Python** for authoring-time generation (already the
   pattern in `Tools/EditorPython/`).
3. **A runtime scripting language** (Lua via a plugin, or Unreal's
   Blueprint scripting) for community missions — a post-launch
   decision, to be taken after the mission format exists.

Do not promise a scripting language in launch marketing until option 3
is actually built.

## What is code

Systems: geodetic positioning, ocean interface, detection model,
ballast/propulsion/reactor simulation, AI controllers, campaign clock.
These are C++ in `Source/ColdWarSubSim/` with Blueprint-exposed
properties so modders can subclass behaviour without touching the
systems.

## Rules for modders (and for us)

- Mods live in their own folders and never overwrite base data files;
  the game loads base tables first, then mod tables, and reports
  conflicts.
- Every data row has a stable ID. Renaming an ID breaks saves and
  mods — don't.
- Licensed data (GEBCO, OSM) has its own rules; mods that redistribute
  derived coastline data must follow the same licences (see
  `Docs/10-Data-Sources.md`).
