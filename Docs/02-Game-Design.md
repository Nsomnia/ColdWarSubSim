# 02 — Game Design

## The first-person boat

The player moves through the submarine in first person (walk, climb
ladders, open hatches between compartments). The boat is the main
level; the ocean is the world outside it. Compartments (Nautilus):
sail/fin, control room / attack centre, torpedo room (bow), crew
quarters and mess, galley, engine room, reactor compartment, stern /
manoeuvring. The 2015 Blender work modelled these as separate
compartment files — see `Docs/Reference/Nautilus-Export-Checklist.md`.

## Stations — every one operable (design proposal)

| Station | What the player does there |
|---|---|
| Helm | Rudder angle, engine telegraph / shaft RPM, course and speed orders |
| Dive / planes | Bow and stern plane angles, depth orders, depth-keeping |
| Ballast panel | Main ballast blow/flood, trim and drain, negative tank, high-pressure air (3,000 psi on Nautilus) |
| Reactor | Rod position, primary pressure/temperature, steam demand, SCRAM |
| Manoeuvring / engineering | Turbine load, electrical plant, battery (diesel boats), damage control board |
| Sonar | Passive broadband/narrowband, active ping (and its consequences), target tracking, towed array when fitted |
| Radar | Surface search, mast raising/lowering, ESM |
| Periscopes | Type 2F attack scope and Type 8B night scope (Nautilus fit), observation, stadimeter ranging, TDC input |
| Fire control (TDC) | Target course/speed/range, angle on the bow, gyro angles, spread, Mk 19 plotter |
| Radio room | Receive HQ traffic, transmit (exposes the boat), VLF loop, BRD-6B / BRA-19 / BRA-9 masts (Nautilus fit) |
| Navigation / chart table | Dead reckoning, fixes, plotting, ocean chart with coastline and bathymetry |
| Galley / mess | Meal planning — better ingredients cost more, raise morale; the crew notices |
| Torpedo room | Tube loading, weapon selection, flood and equalise, reload drills |

Delegation: any station can be handed to its officer, who performs at
that officer's skill level. Taking a station yourself is how you beat
a novice crew — and how you learn the boat. Optional voice control was
proposed in 2015; treat as a post-launch idea, not a launch feature.

## Movement and physics (design proposal)

- Surfaced and submerged handling differ: buoyancy, trim, plane
  authority and speed are functions of depth, speed and ballast state.
- Depth-keeping is a skill: at low speed the boat is sluggish on the
  planes; at high speed it is twitchy. Flooding the wrong tank at the
  wrong time is a story, not a game-over screen — unless it is.
- Diesel boats must snorkel to charge batteries and run diesels;
  snorkelling exposes a mast and a wake. Nuclear boats are free of
  that, and pay for it in reactor management instead.

## Combat

- **Torpedo attack:** periscope or sonar bearings → TDC solution →
  spread → fire → evade. Straight-runners (Mk 14/16) need a good
  solution; homing Mk 37s (1957+) forgive a bad one and announce
  themselves. Wire guidance does not exist in this window.
- **Guns:** deck guns exist on diesel boats (GUPPY/Tang) for surfaced
  action against small craft. Nautilus has no deck gun — do not add
  one. See `Docs/04-Ships-Submarines.md`.
- **Missiles:** early cruise missiles (Regulus on US boats, Soviet
  P-5 on Juliett/Echo) are surfaced-launch, slow to ready, and a
  statement of intent. Ballistic missiles are not a player system in
  this window.
- **ASW against the player:** depth charges, hedgehogs, homing
  torpedoes, sonobuoys, MAD, radar. Evasion is depth, speed, thermal
  layers and silence — not hit points.

## Crew, morale and logistics

- Roster: officers (12) and enlisted (50–100) per the 2015 design,
  each with department, skills, morale, fatigue and rank.
- Passive abilities always apply; active abilities are player-triggered
  and time-limited (e.g. torpedo officer: reload 25% faster for 2 h).
- Morale decays with patrol length, bad food, casualties and depth
  charging; recovers with good food, victories and time in port.
  Low morale slows everything and breaks things more often.
- Spare parts, food, torpedoes and fuel are loaded before sailing with
  upgrade points. Difficulty changes how much this matters: on
  Landlubber it is background; on Subnut it decides patrols.

## Difficulty

Landlubber → Subnut (see `Docs/00-Vision.md`). Difficulty is a set of
independent realism toggles (auto-TDC, auto-ballast, crew morale,
realistic reloads, unlimited vs limited spares, external camera,
map contact updates), not a single slider — so a player can play
Subnut navigation with Landlubber torpedoes if they want.

## UI

- In-world instruments first: gauges, dials, plotter, periscope
  graticule. HUD is minimal and diegetic where possible.
- Chart table is the strategic UI: coastline, bathymetry, contacts,
  patrol area, time-compression controls.
- Captain's log and diary are in-game text, searchable and filterable
  by entry type (contact, firing, sinking, breakdown, HQ message).

## Modding

See `Docs/08-Modding.md`. The short version: data-driven everything
(CSV tables in `Content/Data/`), date-gated tech in data, and a
scripting hook for missions. A player should be able to add a boat,
a weapon or a patrol without touching C++.
