# 00 — Vision

## The game in one sentence

*Silent Hunter* rebuilt for the Cold War: you are the captain of a
nuclear submarine in an alternate 1954–1962 where the Cold War turns
hot, and you can walk your boat, work every station, and fight a
dynamic campaign across a whole ocean.

## Design pillars

1. **The boat is a place, not a menu.** First-person exploration of
   the submarine and of the docks and pens. Every station is a physical
   object you walk up to and operate: helm, dive planes, ballast panel,
   reactor controls, sonar stack, radar, periscopes, TDC, radio room,
   chart table. (Design proposal — see `Docs/02-Game-Design.md`.)
2. **The ocean is a planet, not a map.** Position is geodetic
   (latitude/longitude/depth). Coastlines come from open data, bases
   sit in their real ports, and a 3,000 km transit is a voyage you
   plan, compress in time, and survive — not a loading screen.
3. **The enemy thinks.** Submarines, surface ships, aircraft and
   coastal batteries run NPC logic against a real detection model:
   sound, speed, depth, thermocline, active vs passive sonar, radar,
   MAD, visual. There is no "spawn behind you" — contacts are found,
   tracked, lost and re-found.
4. **The crew is the game.** Officers and enlisted men with skills,
   morale, fatigue and promotions. A good sonar operator is worth more
   than a new torpedo. A tired crew breaks things.
5. **History is the spine, not the cage.** Dates, ships, weapons and
   bases are historically accurate for 1954–1962; the *war itself* is
   alternate history, so the player — not the textbook — decides how
   it ends.

## Lineage — what we inherit from whom

| Game | What it teaches us |
|---|---|
| *Silent Service* (MicroProse, 1985) | The template: patrol/tonnage campaign, periscope + TDC attack loop, time compression as a core mechanic, accessible command-level play |
| *Silent Hunter III* (2005) | The genre peak: dynamic open campaign, realism toggles, crew management, moddability |
| *Silent Hunter 5* (2010) | Walkable 3D interior; date-gated upgrades (the `.upc` system the 2015 design explicitly planned to copy for tech gating) |
| *688(I) Hunter/Killer* (1997), *Dangerous Waters* (2005) | Multi-station crew gameplay — sonar, fire control and helm each fully modelled |
| *Red Storm Rising* (1988) / *Cold Waters* (2017) | The narrative model: Cold War gone hot, dynamic campaign, authentic Soviet tactics. Proof the genre sells |
| *UBOAT* (2019–2024) | Crew as survival/sandbox: morale, fatigue, injury, discipline, damage control |
| *Wolfpack* (2019) | First-person co-op stations — the closest existing execution of the "work the levers yourself" vision. SubSim-funded; see `Docs/11-History-Legacy.md` |

## Scope — what is in, what is out

**In (1954–1962 window):** US and Soviet playable campaigns; Nautilus
as the US starting nuclear command (after a diesel-boat prologue — see
`Docs/01-Story-Campaign.md`); Whiskey/Zulu/November Soviet boats;
torpedoes (Mk 14/16/37), deck guns on diesel boats only, early cruise
missiles; North Atlantic, Norwegian Sea, Mediterranean, Pacific
theatres; Groton, Norfolk, Charleston, Pearl Harbor, Holy Loch (1961+),
Polyarny, Severomorsk, Gadzhiyevo, Vladivostok, Balaklava.

**Out (for now, or as late-campaign unlocks only):** SSBNs and ballistic
missiles as playable systems, post-1962 weapons (Mk 48, 1972), nuclear
depth charges as a player weapon, multiplayer. These are documented as
explicit anachronism traps in `Docs/04-Ships-Submarines.md` — do not
let them leak into the 1954 baseline.

## Difficulty — Landlubber to Subnut (from the 2015 design)

- **Landlubber:** torpedoes hit where you aim, ballast and trim are
  automatic, crew stays happy. Point, shoot, sail.
- **Intermediate steps:** progressively manual TDC, manual ballast and
  trim, realistic reload times, crew morale and fatigue.
- **Subnut:** manual solutions with stopwatch and plotting, reactor
  temperature and equipment breakdowns, realistic reloads, morale
  consequences for long patrols. For die-hards only.

## Success criteria for the first playable slice (M1)

See `Docs/12-Roadmap.md`. In short: leave Groton surfaced, dive,
run a sonar contact, fire a (dummy) torpedo solution, return to pen —
all inside one harbour theatre, at 1x time, with the boat walkable.
