# ⚓ ColdWarSubSim — Operation Trident

> **A Cold War submarine simulator in Unreal Engine 5.9.** Walk the boat. Work every station. Fight a war that never happened — in boats that very much did.

[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Unreal Engine 5.9](https://img.shields.io/badge/Unreal%20Engine-5.9-blue.svg)](ColdWarSubSim/ColdWarSubSim.uproject)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey.svg)](Docs/13-Setup-Guide.md)
[![Status: Pre-Alpha](https://img.shields.io/badge/status-Pre--Alpha-orange.svg)](Docs/12-Roadmap.md)
[![ModDB](https://img.shields.io/badge/ModDB-Operation%20Trident-red.svg)](https://www.moddb.com/games/redwater-cold-war-subsim)
[![SubSim](https://img.shields.io/badge/SubSim-Forum-blue.svg)](https://www.subsim.com/radioroom/showthread.php?t=218165)

**[📖 Docs](Docs/00-Vision.md) · [🗺️ Roadmap](Docs/12-Roadmap.md) · [🧰 Setup](Docs/13-Setup-Guide.md) · [🤝 Contributing](CONTRIBUTING.md) · [🧭 Migration](MIGRATION.md) · [⚖️ License](LICENSE)**

> ⚠️ **Skeleton / pre-alpha.** Design docs, a `.uproject`, C++ boilerplate, CSV data tables, and Content stubs. The C++ editor target builds on Linux with UE 5.9.0 and loads headless (`-nullrhi`), but the GUI editor has not been opened and nothing is playable yet. See [`TODO.md`](TODO.md) for the exact verified state.

---

## 🚢 What is this thing?

*Silent Hunter* rebuilt for the Cold War. You are the captain of a nuclear submarine in an alternate Cold War that turns hot — campaign horizon **1954–1991, phased** (baseline 1954–1962; later eras unlock by historical date). You can walk your boat, work every station, and fight a dynamic campaign across a whole ocean.

Five ideas hold the whole game up:

1. **The boat is a place, not a menu.** First-person. You walk up to the helm, the dive planes, the ballast panel, the reactor controls, the sonar stack, the periscope, the TDC, the radio room, and the chart table — and you operate them.
2. **The ocean is a planet, not a map.** Position is geodetic: latitude, longitude, depth. Coastlines come from open data, bases sit in their real ports, and a 3,000 km transit is a voyage you plan, compress in time, and survive.
3. **The enemy thinks.** Subs, surface ships, aircraft, and coastal batteries run real NPC logic against a detection model built on sound, speed, depth, and the thermocline. Contacts are found, tracked, lost, and re-found. Nothing spawns behind you.
4. **The crew is the game.** Officers and enlisted men with skills, morale, fatigue, and promotions. A good sonar operator is worth more than a new torpedo.
5. **History is the spine, not the cage.** Dates, ships, weapons, and bases are accurate for 1954–1962. The war itself is alternate history — you decide how it ends.

---

## 🛥️ The boats

You start in a diesel boat and earn the atom. That is the whole arc of the game, and of the real navy in the 1950s.

| Boat | Side | Role |
|---|---|---|
| **Pampanito-class GUPPY** | 🇺🇸 US | Your first command. Diesel. The tutorials live here. |
| **USS Nautilus (SSN-571)** | 🇺🇸 US | First nuclear command, from 30 September 1954. |
| **Whiskey-class (Project 613)** | 🇷🇺 Soviet | Your first Soviet command. Diesel. |
| **November-class (Project 627)** | 🇷🇺 Soviet | First Soviet nuclear boat, from 1959. Fast. Loud. |
| Skate, Skipjack, Thresher/Permit | 🇺🇸 US | Later commands, date-gated. |
| Romeo, Golf, Juliett, Echo | 🇷🇺 Soviet | Later commands, date-gated. |

**USS Nautilus, by the numbers:** commissioned 30 September 1954, the world's first nuclear-powered submarine. 24 knots submerged, 21–22 surfaced. 700 ft test depth. 3,000 psi high-pressure air. Fuel rated for one year — it lasted eighteen months. On 3 August 1958 she crossed the North Pole under the ice (Operation Sunshine). And yes: she carried a Coke machine, an ice-cream machine, a jukebox, and a projector. The crew ate well while the world held its breath.

---

## 🗺️ The war

It is 1954. A shooting incident in the Barents Sea — a Soviet Whiskey and an American destroyer, both captains convinced the other fired first — escalates into an undeclared naval war, then a declared one. No invasion of Europe. The war is fought the way the navies of 1954 could fight it: under the sea, on the sea lanes, and in the air over the GIUK gap.

**Theatres:** North Atlantic · Norwegian Sea · Mediterranean · Pacific

**Home ports:** Groton, Norfolk, Charleston, Pearl Harbor, Holy Loch (1961+) · Polyarny, Severomorsk, Gadzhiyevo, Vladivostok, Balaklava — home of the Object 825 GTS underground pen, a whole submarine base carved inside a mountain.

**Arsenal:** Mk 14 / Mk 16 / Mk 37 torpedoes. Deck guns on diesel boats only. Early cruise missiles. And a hard rule: no Mk 48s (1972), no SSBNs as playable boats, no nuclear depth charges as a player weapon. Anachronisms get sunk on sight — see `Docs/04-Ships-Submarines.md`.

**Difficulty:** Landlubber → Subnut. Landlubber: torpedoes hit where you aim, ballast and trim are automatic, crew stays happy. Subnut: manual TDC solutions with a stopwatch and a plotting table, reactor temperatures, breakdowns, realistic reloads, and morale consequences for long patrols. For die-hards only.

---

## 📦 What's actually in this repo

| Path | Contents |
|---|---|
| [`Docs/`](Docs/00-Vision.md) | 15 design docs: vision, story, game design, world/ocean, ships, AI, time, audio/visual, modding, tech stack, data sources, history, roadmap, setup, glossary |
| [`ColdWarSubSim/`](ColdWarSubSim/README.md) | The UE 5.9 project: `.uproject`, `Config/`, `Source/` (C++ module + 49 boilerplate classes), `Content/` (data tables + granular stubs) |
| [`SourceAssets/`](SourceAssets/) | Procedural Blender source assets (Nautilus exterior first) |
| [`Docs/Reference/`](Docs/Reference/REPO-MAP.md) | Blender→UE5 pipeline, external-project research, repo map |
| [`Docs/Agent/`](Docs/Agent/WORKFLOW.md) | LLM workflow, toolchain, skills index (start here for autonomous dev) |
| [`Tools/`](Tools/GeoPipeline/README.md) | Geo-data pipeline, headless Editor Python generator, Unreal MCP notes |
| [`Tests/`](Tests/Source/Tests/README.md) | Automation test plan |
| [`.review/`](.review/README.md) | Completed tasks awaiting Derek's playtest |
| [`Graveyard/`](Graveyard/README.md) | Retired files (quarantine, never silently deleted) |
| [`MIGRATION.md`](MIGRATION.md) | How the 2015 tree was archived and cleaned off `master` |
| [`TODO.md`](TODO.md) | Current verified/unverified status, next tasks, human installs |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | Ground rules: no binaries, no purchased assets, facts need sources |

Start at [`Docs/00-Vision.md`](Docs/00-Vision.md), then [`Docs/12-Roadmap.md`](Docs/12-Roadmap.md) (M0 → M4). The first playable slice (M1): leave Groton surfaced, dive, run a sonar contact, fire a dummy torpedo solution, return to pen — all inside one harbour theatre, at 1x time, with the boat walkable.

---

## 🧰 Build it / run it

1. Install **Unreal Engine 5.9** (see [`Docs/13-Setup-Guide.md`](Docs/13-Setup-Guide.md)).
2. Open [`ColdWarSubSim/ColdWarSubSim.uproject`](ColdWarSubSim/ColdWarSubSim.uproject) in the editor. Water + PythonScriptPlugin are already enabled.
3. Expect editor warnings about the missing `GrotonHarbour` map until M1 builds it. Run `git lfs install` once per clone (binary assets are LFS-tracked).
4. For AI-assisted work see [`AGENTS.md`](AGENTS.md), [`TODO.md`](TODO.md) and [`Tools/MCP/README.md`](Tools/MCP/README.md).

Full steps, plugins, and the "verify before you buy" list live in [`Docs/13-Setup-Guide.md`](Docs/13-Setup-Guide.md) and [`Docs/09-Tech-Stack.md`](Docs/09-Tech-Stack.md).

---

## 🤝 Join the crew

Read [`CONTRIBUTING.md`](CONTRIBUTING.md) first. Short version:

- **No binaries in the repo.** No `.uasset`, `.umap`, `.fbx`, `.blend`, `.zip`, or GIS data. Generated stuff stays local (git-ignored). Binary assets go through Git LFS — see [`.gitattributes`](.gitattributes).
- **No purchased assets.** Oceanology, Fab content, Cesium tokens — bought per-developer, installed locally, never committed.
- **Facts need sources.** Ship data, dates, base locations, and weapon specs go in [`Content/Data/`](ColdWarSubSim/Content/Data/) with a `Source` column. If a figure is approximate, say so. Do not silently pick the flattering number.
- **C++ first, Blueprints second.** Gameplay logic belongs in the C++ classes under `Source/ColdWarSubSim/`; Blueprints wire presentation, animation, and level content on top.
- **Design proposals are labelled as proposals.** A proposal is a decision to be made, not a fact.

Project lead: **Derek Vanee (Nsomnia), Tek Game Studio.** Design discussion lives on the SubSim threads below. Be kind, be specific, cite your sources — this project runs on volunteer enthusiasm and naval history nerds.

---

## 📜 History — the short, true version

- **2015 — the first dive.** Derek starts the project in February, under Tek Game Studio: Blender and UE4, mostly Blueprint and some C++. Five weeks, 37 commits: the Nautilus exterior hull, six compartment files, a modelled and textured Mk 14 torpedo, SSN-571 blueprints, NavSource photos. He emailed 126 Nautilus crew members and got hi-res drawings of the forward compartments from a veteran. The design thread opens on SubSim, 2 February 2015.
- **2016 — Operation Trident.** Restarted in January under the name **Operation Trident** (working title **Project RedWater**). Seven pre-tech demos, v0.05–v0.11, land on ModDB between 10 February and 28 March 2016 — v0.06 adds bubble FX, v0.07 the Mk 14 (fired with the `U` key), v0.11 the depth-gauge and bearing shaders. A June 2016 forum post says the code lives in SVN on Derek's own hosting, moving to Perforce on 1 July 2016. Then the project goes quiet — for ten years. *(Update 2026-12-24: Derek recovered his Google Drive backup — 2016 GDDs and UE4-era projects inventoried in [`Docs/15-Legacy-and-Drive-Intake.md`](Docs/15-Legacy-and-Drive-Intake.md); the GDDs are the main salvage, the lost SVN project itself was not in the drop.)*
- **2026 — the reboot.** The 2015 tree is preserved byte-for-byte on branch **`archive/2015-legacy`** (commit `2e5cfcd`, 14 March 2015; 1,233 files, ~2 GB). This tree is the UE5 reboot: fresh design docs, a UE 5.9 project, C++ boilerplate, data tables, and the granular Content stubs you see above. The hunt for the 2016 files continues — if they surface, they get their own archive branch before anything is built on them.

One old claim needs care: a story about a SubSim donation to this project is **unverified**. A full read of both SubSim threads found no donation to the project — the only donation mechanism found is Derek's own `paypal.me/OpTrident` solicitation from the restart era, and SubSim's documented funding went to *Projekt Messerwetzer* (2002) and *Wolfpack* (Neal Stevens funded and produced it from 21 June 2016). Do not repeat the donation claim as fact. Full sourcing in [`Docs/11-History-Legacy.md`](Docs/11-History-Legacy.md).

---

## 🔗 Links

- 🎮 **ModDB — Operation Trident: Cold War Subsim '46–'91** (the 2016 pre-tech demos): https://www.moddb.com/games/redwater-cold-war-subsim
- 💬 **SubSim — "My Future Cold War 1945-1991 Sub Sim Project"** (design thread, 2 Feb 2015, 15 pages): https://www.subsim.com/radioroom/showthread.php?t=218165
- 💬 **SubSim — "Project Operation Trident Official Development Log"** (restart thread, Jan 2016): https://www.subsim.com/radioroom/showthread.php?t=224205
- 📋 **Trello board** (login-walled as of November 2026 — contents unread without a Trello login; it is not known whether the board is private or deleted): https://trello.com/b/W4yrCFe2/coldwarsubsim-wip
- 🏛️ **SubSim** (subsim.com — founded by Neal Stevens, 26 January 1997; the community that kept the sub-sim genre alive and funded *Wolfpack*)
- 🖥️ **GitHub:** `Nsomnia/ColdWarSubSim` — branch `archive/2015-legacy` holds the complete 2015 tree

---

## 🖼️ Coming soon — to fill in later

- **Screenshots** — *coming soon: no in-editor screenshots exist yet.*
- **Downloads / releases** — *coming soon: no playable build yet. The 2016 pre-tech demos live on [ModDB](https://www.moddb.com/games/redwater-cold-war-subsim) meanwhile.*
- **Public roadmap page** — *coming soon: [`Docs/12-Roadmap.md`](Docs/12-Roadmap.md) is the roadmap for now.*
- **Trailer** — *coming soon.*
- **Discord / forum** — *coming soon: discussion lives on the SubSim threads for now.*

---

## ⚖️ License

MIT License — see [LICENSE](LICENSE). Copyright (c) 2015-2026 Derek Vanee (Nsomnia).

Use the code, use the assets, build on it — that is the point. The 2015 tree on `archive/2015-legacy` keeps its original GPL v2 `LICENSE`; this reboot is MIT. Third-party assets and data carry their own licences — see [`Docs/10-Data-Sources.md`](Docs/10-Data-Sources.md). Never commit purchased marketplace assets or raw GIS data.

---

*Run silent, run deep. Dive, dive, dive.* 🤫
