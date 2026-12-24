# Content/

Everything the game shows, plays, or sounds like lives under here — or will, once M1 starts building it in the editor. Real `.umap` / `.uasset` files are binary and cannot be fabricated as text, so every folder currently holds a small `README.md` stub describing the UE asset that belongs there. Granular on purpose: many small files are cheap for agents to traverse; one monolithic doc is not.

| Folder | What lives there |
|---|---|
| `Maps/` | Levels: harbours, pens, docks, open ocean, theatres. Planned maps in `Maps/README.md` (GrotonHarbour, BalaklavaPen, OpenOcean, Transition). |
| `Blueprints/` | Presentation and wiring on top of the C++ classes in `Source/ColdWarSubSim/`. `BP_` actors, `WBP_` widgets. No logic that belongs in C++. |
| `Materials/` | Ocean, hull, interior, sky, coastline. Oceanology's ocean material is the starting point. |
| `Audio/` | Sonar, engine, ambient, weapons, UI, voice, music. The klaxon is sacred. |
| `Characters/` | Crew meshes and animations. Officers and enlisted, not mannequins. |
| `Particles/` | Bubbles, wake, explosions, smoke. Do not ship without bubbles. |
| `Textures/` | Texture sources. LFS only — see `/.gitattributes`. |
| `Animations/` | Crew and station animations. Hands on hardware, every time. |
| `Data/` | CSV data tables: submarines, torpedoes, bases, aircraft, ships, batteries, missions. Facts need sources. |

Rules (from `CONTRIBUTING.md`): no binaries without LFS, no purchased assets, no raw GIS data. Material parameters that gameplay depends on are driven from C++ (`OceanManager`), not hand-tuned per level. Regenerate the stubs any time with `Tools/GenerateContentStubs.py` — re-running is safe, existing files are left alone.
