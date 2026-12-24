#!/usr/bin/env python3
"""Generate Content stub READMEs for the ColdWarSubSim UE5 reboot.

Real .umap/.uasset files are binary and cannot be fabricated as text,
so every Content folder gets a small README.md stub describing the UE
asset that will live there. Granular on purpose: many small files are
cheap for agents to traverse; one monolithic doc is not.

Run from the repo root:
    python3 Tools/GenerateContentStubs.py

Re-running is safe: existing README.md files are left alone.
"""

import os

CONTENT_ROOT = os.path.join(
    os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
    "ColdWarSubSim",
    "Content",
)

STUBS = {
    "Maps/Shores": (
        "The edge of the world. Shoreline geometry, beaches, cliffs, and the surf line where the ocean meets the land — Groton's Thames riverbank, the Kola coast, Balaklava's cliffs. Where the sea turns turquoise, you are too close to land."
    ),
    "Maps/Sea": (
        "Open water, no land in sight. The sea itself as a level: swells, chop, and the long grey nothing that makes a sonar contact feel like Christmas morning."
    ),
    "Maps/OpenOcean": (
        "Procedural ocean test map. Geodetic positioning and transit mode live here — the proving ground for sailing 3,000 km without a loading screen. Planned map: OpenOcean (see Content/Maps/README.md)."
    ),
    "Maps/CoastalWaters": (
        "Shallow water, busy water. Fishing boats, coastal traffic, minefields, and the places a 300-foot submarine has no business being — which is exactly why they are fun."
    ),
    "Maps/Cities": (
        "Ports seen from the water. Skyline silhouettes, dockside cranes, lights at night. Backdrop for now — walking the docks is a later milestone, maybe."
    ),
    "Maps/SubPens": (
        "Concrete, steel, and secrets. Balaklava's Object 825 GTS underground pen, Polyarny, Gadzhiyevo — the places boats hide. Home base for the Soviet side. Planned map: BalaklavaPen (see Content/Maps/README.md)."
    ),
    "Maps/Dock": (
        "Where patrols begin and end. Piers, cranes, fuel lines, torpedo loading, and the crew walking aboard. M1's Groton vertical slice starts here. Planned map: GrotonHarbour (see Content/Maps/README.md)."
    ),
    "Maps/Harbors": (
        "The harbours themselves: Groton, Norfolk, Charleston, Pearl Harbor, Holy Loch (1961+), Polyarny, Severomorsk, Gadzhiyevo, Vladivostok. Each harbour map is a level; each level is a homecoming."
    ),
    "Maps/Transition": (
        "Lightweight transition map for level streaming. A blank-ish holding pen the game hides you in while the next theatre loads. Nobody's favourite map. Everybody's most-used map."
    ),
    "Maps/Arctic": (
        "Ice, aurora, and the top of the world. Operation Sunshine — the 1958 North Pole transit — is a scripted mission here. Nautilus did it for real on 3 August 1958."
    ),
    "Maps/Mediterranean": (
        "Warm water, cold war. The Med theatre: the Sixth Fleet, the Soviet 5th Eskadra, and a bathtub full of sonar contacts."
    ),
    "Maps/Atlantic": (
        "The GIUK gap and the North Atlantic convoy routes. Greenland–Iceland–UK: the chokepoint the whole war hinges on. The main hunting ground."
    ),
    "Maps/Pacific": (
        "The big empty. Pearl Harbor to Vladivostok, with a whole ocean in between. Time compression earns its keep here — up to 4096x."
    ),
    "Blueprints/Boat": (
        "Boat Blueprints live here, subclassed from the C++ pawns: BP_Nautilus (ANautilusPawn), BP_SubmarineBase (ASubmarinePawn). Presentation and wiring only — no logic that belongs in C++."
    ),
    "Blueprints/Boat/Nautilus": (
        "BP_Nautilus: SSN-571, the world's first nuclear boat. Commissioned 30 September 1954. 24 knots submerged, 700 ft test depth, and a reactor that never needs surfacing to breathe."
    ),
    "Blueprints/Boat/Diesel": (
        "The diesel boats: GUPPY conversions — the Pampanito class on the US side, the player's first command — and the boats that taught the navy to hunt quietly before the atom arrived."
    ),
    "Blueprints/Boat/Soviet": (
        "Whiskey (Project 613), Zulu, and the November class (Project 627) — fast, loud, and proud of it. The Soviet side starts here."
    ),
    "Blueprints/Stations": (
        "Station Blueprints. One folder per station, each subclassing its matching *Station C++ class. Walk up, grab the wheel, be the crew."
    ),
    "Blueprints/Stations/Helm": (
        "BP_HelmStation: rudder, engine telegraph, and the course you actually steer. The wheel is not decorative."
    ),
    "Blueprints/Stations/Dive": (
        "BP_DiveStation: dive planes, ballast panel, trim. The difference between 60 feet and the bottom is a steady hand."
    ),
    "Blueprints/Stations/Sonar": (
        "BP_SonarStation: the stack, the headphones, the waterfall. Passive listening is how you find them without them finding you."
    ),
    "Blueprints/Stations/Radar": (
        "BP_RadarStation: AN/BPS-5A and friends. Wonderful for finding ships. Terrible for staying hidden — radar betrays you the moment you switch it on."
    ),
    "Blueprints/Stations/Periscope": (
        "BP_PeriscopeStation: up, down, and the only daylight the crew sees on patrol. Bearings, stadimeter, attack scope."
    ),
    "Blueprints/Stations/FireControl": (
        "BP_FireControlStation: the TDC. Angle on the bow, speed, range — feed it right and the torpedo does the rest. Feed it wrong and the fish swims past."
    ),
    "Blueprints/Stations/Weapons": (
        "BP_WeaponsStation: torpedo tubes, reloads, and the deck gun. Diesel boats only — Nautilus never carried one, and do not let anyone tell you otherwise."
    ),
    "Blueprints/Stations/Reactor": (
        "BP_ReactorStation: the S2W plant. Temperatures, pressures, and the quiet hum of a reactor that lets you stay down for months. Respect it."
    ),
    "Blueprints/Stations/Navigation": (
        "BP_NavigationStation: chart table, Mk 19 plotter, and the dead reckoning that keeps you off the rocks in the years before satellites existed."
    ),
    "Blueprints/Stations/Radio": (
        "BP_RadioStation: receive orders, send contact reports — surfaced, snorkelling, or trailing an antenna. Underwater, nobody can hear you. That is the point."
    ),
    "Blueprints/Weapons": (
        "Weapon Blueprints, subclassed from ATorpedoActor and friends. The business end of the boat."
    ),
    "Blueprints/Weapons/Torpedoes": (
        "BP_Torpedo_Mk14 / Mk16 / Mk37. The Mk 14: 1940s tech, two speeds, two ranges — in the 2016 demos you fired it with the U key. The Mk 37 homes in. 1957 tech, date-gated."
    ),
    "Blueprints/Weapons/DeckGun": (
        "Deck guns live here — diesel boats only. A 5-inch gun on a submarine is a bold life choice and a great way to start a surface gunfight you will lose."
    ),
    "Blueprints/Weapons/Missiles": (
        "Early cruise missiles. Regulus and friends — big, slow, and the reason the boat has to surface to shoot. Anachronism trap: no ballistic missiles as playable systems in 1954–62."
    ),
    "Blueprints/Weapons/DepthCharges": (
        "Depth charges: the enemy's answer to you. Hedgehogs, patterns, and the sound no submariner ever wants to hear getting closer."
    ),
    "Blueprints/AI": (
        "AI Blueprints on top of the C++ controllers. The enemy thinks — contacts are found, tracked, lost, and re-found. Nothing spawns behind you."
    ),
    "Blueprints/AI/Submarines": (
        "Enemy submarine AI: Whiskeys that hunt convoys, Novembers that run loud and fast, and hunter-killers that hunt you."
    ),
    "Blueprints/AI/SurfaceShips": (
        "Destroyers, frigates, merchants, carriers. Convoys, task groups, and the escorts whose entire job is ruining your day."
    ),
    "Blueprints/AI/Aircraft": (
        "Maritime patrol aircraft. The P-3 Orion arrives in August 1962 — the campaign's hardest ASW threat, right at the end of the window. Until then it is Neptunes and patience."
    ),
    "Blueprints/AI/CoastalBatteries": (
        "Sopka coastal cruise-missile batteries (Soviet shores, from 1958). The shoreline shoots back."
    ),
    "Blueprints/UI": (
        "UI Blueprints (WBP_ widgets) on top of the C++ widget classes. Dials, gauges, and the chart table — the face of the boat."
    ),
    "Blueprints/UI/Widgets": (
        "WBP_Sonar / WBP_Chart / WBP_Helm / WBP_Crew. The screens you stare at for hours. Make them readable at 2 a.m. in red light."
    ),
    "Blueprints/UI/HUD": (
        "BP_HUD: the heads-up display. Bearing, depth, speed, time compression — the numbers that matter, where your eyes already are."
    ),
    "Blueprints/Characters": (
        "Character Blueprints: the wiring for the crew as visible people, on top of the meshes in Content/Characters/. Officers and enlisted men with skills, morale, and fatigue — not mannequins."
    ),
    "Blueprints/Characters/Crew": (
        "Enlisted crew Blueprints: the hands that load torpedoes, turn valves, and cook the food. Morale decays on long patrols and recovers in port — and with good food."
    ),
    "Blueprints/Characters/Officers": (
        "Officer Blueprints: sonar, weapons, engineering, navigation. Each runs a department, with passive skills and time-limited active abilities."
    ),
    "Blueprints/Characters/Captain": (
        "The captain — that is you. First-person, walkable, and the only person on the boat who gets to give orders and take the blame."
    ),
    "Blueprints/Environment": (
        "Environment Blueprints: the world around the boat. Ocean, sky, weather — the stage the war plays on."
    ),
    "Blueprints/Environment/Ocean": (
        "BP_Ocean: the Oceanology ocean actor, once the plugin is installed. Its ocean material is the starting point — do not fight it with a custom ocean material until M2 proves the need."
    ),
    "Blueprints/Environment/Weather": (
        "Weather: fog, storms, sea state. Bad weather hides you and blinds you in equal measure — the ocean's oldest bargain."
    ),
    "Materials/Ocean": (
        "Ocean materials. Oceanology's ocean material is the starting point; custom work only where M2 proves the need."
    ),
    "Materials/Ocean/Surface": (
        "Ocean surface: swells, chop, foam, and the glitter path of the sun. The most-stared-at surface in the game."
    ),
    "Materials/Ocean/Underwater": (
        "Underwater post-process: depth colour, exponential fog, god-ray light functions. Below 100 feet the world goes green, then black."
    ),
    "Materials/Hull": (
        "Hull materials: grey-green topsides, black anti-fouling below the waterline, weathering, draft marks. Nautilus wore many coats — get the 1954 one right."
    ),
    "Materials/Hull/Exterior": (
        "Exterior hull plating, anechoic coating (Alberich — the SH5-style upgrade example from the 2015 thread), and the sail."
    ),
    "Materials/Hull/Weathering": (
        "Rust streaks, salt, wear. A boat that has been at sea for sixty days should look like it."
    ),
    "Materials/Interior": (
        "Interior materials: painted steel, brass, bakelite, gauge faces — and the red night-lighting variant, because submariners live in the dark even at noon."
    ),
    "Materials/Interior/Steel": (
        "Painted steel bulkheads, decks, and the pipes that run everywhere. Every compartment is a maze of it."
    ),
    "Materials/Interior/BrassBakelite": (
        "Brass fittings, bakelite switches, and the warm 1950s hardware that makes the boat feel like a machine, not a spaceship."
    ),
    "Materials/Interior/Gauges": (
        "Gauge faces: depth, pressure, RPM, reactor temperature. Readable at a glance, accurate to the period. A wrong gauge face is a bug, not a style choice."
    ),
    "Materials/Interior/RedLighting": (
        "Red night lighting variant. Red light preserves night vision — and makes everything look like a submarine movie, which is the point."
    ),
    "Materials/Sky": (
        "Sky materials: the dome over the whole ocean. Day, night, and the grey in between."
    ),
    "Materials/Sky/DayNight": (
        "Day/night cycle driven by the campaign clock and the boat's real latitude. The sun sets when the sun sets — check the date, not the mood."
    ),
    "Materials/Sky/Clouds": (
        "Clouds: the weather's calling card. Low scud means a storm is coming; high cirrus means a long, boring transit."
    ),
    "Materials/Coastline": (
        "Coastline foam and shallow-water colour, driven by the coastline distance-field texture (see Docs/03-World-Ocean.md). Where the sea turns turquoise, you are too close to land."
    ),
    "Materials/Terrain": (
        "Terrain materials for the coastline and harbour approaches. Cliffs, beaches, docks — the land the boat visits but never lives on."
    ),
    "Materials/Effects": (
        "Effect materials: god rays, fog volumes, and the light functions that make 300 feet of green water feel like 300 feet of green water."
    ),
    "Audio": (
        "Audio. Everything the boat sounds like — and the ocean, which is never silent, no matter what the movies tell you."
    ),
    "Audio/Sonar": (
        "Sonar audio: passive broadband hiss, narrowband tonals, the active ping, and the AN/WQC-2 underwater telephone. The ping is the most famous sound in naval movies for a reason."
    ),
    "Audio/Engine": (
        "Engine audio: diesel rumble, reactor hum, the screw's cavitation. A November-class boat at speed is audible for miles — the game should make you feel that."
    ),
    "Audio/Ambient": (
        "Ambient audio: hull creaks, water against steel, ventilation, footsteps in a steel tube. The boat breathes. Record it breathing."
    ),
    "Audio/Weapons": (
        "Weapon audio: torpedo launch transient, the run, the hit — and the depth charge, the sound that ends conversations."
    ),
    "Audio/UI": (
        "UI audio: the diving klaxon (ah-OO-gah), alarm bells, and the quiet clicks of switches. The klaxon is sacred. Get it right."
    ),
    "Audio/Voice": (
        "Voice: crew callouts and reports. Placeholder for now — recording comes later, once the stations are playable."
    ),
    "Audio/Music": (
        "Music: menu and ambient score. Placeholder — the boat's own sounds are the soundtrack until a composer signs on."
    ),
    "Characters": (
        "Character assets: the crew as visible people, not just names on a roster. First-person means you see them working the boat."
    ),
    "Characters/Crew": (
        "Enlisted crew meshes and animations: loading torpedoes, turning valves, standing watch. 50–100 of them, per the 2015 design."
    ),
    "Characters/Officers": (
        "Officer meshes: department heads with a face and a name. The sonar officer's frown is a gameplay feature."
    ),
    "Characters/Captain": (
        "The captain's own visible body for first-person. Hands on the wheel, not a floating camera."
    ),
    "Particles": (
        "Particle systems: the small things that sell the big ocean."
    ),
    "Particles/Bubbles": (
        "Bubble FX: screws turning make bubbles — the 2016 demos had this working in v0.06, so the bar is already set. Do not ship without bubbles."
    ),
    "Particles/Wake": (
        "Wake and bow spray. A surfaced boat at 20 knots leaves a signature you can see for miles — and so can the enemy."
    ),
    "Particles/Explosions": (
        "Explosions: torpedo hits, depth-charge bursts, and the water column that follows. Loud, tall, and final."
    ),
    "Particles/Smoke": (
        "Smoke: diesel exhaust, damage, fires. Where there is smoke, there is a damage-control party."
    ),
    "Textures": (
        "Texture sources. Committed textures go through LFS — check .gitattributes before adding anything bigger than a thumbnail."
    ),
    "Textures/Hull": (
        "Hull textures: plating, draft marks, hull numbers. SSN-571 wore '571' proudly — get the font right."
    ),
    "Textures/Interior": (
        "Interior textures: placards, labels, gauge faces, the Coke machine. Yes, Nautilus had a Coke machine. And an ice-cream machine. And a jukebox. The crew ate well."
    ),
    "Textures/Ocean": (
        "Ocean textures: normal maps, foam, caustics. The sea's skin, tiled until it looks like water and not wallpaper."
    ),
    "Textures/UI": (
        "UI textures: dial faces, chart paper, the Mk 19 plotter table. Paper charts in a nuclear submarine — the 1950s were a different world."
    ),
    "Textures/Coastline": (
        "Coastline textures: the distance-field data that drives foam and shallow colour. Processed tiles only — never raw GIS data (see CONTRIBUTING.md)."
    ),
    "Animations": (
        "Animation assets: how the crew moves in a steel tube built for people shorter than you."
    ),
    "Animations/Crew": (
        "Crew animations: walking the boat (watch your head — Nautilus passageways were not built for tall people), climbing ladders, working valves."
    ),
    "Animations/Stations": (
        "Station animations: turning the wheel, spinning the periscope, cranking the TDC. Hands on hardware, every time."
    ),
}


def main():
    created = 0
    skipped = 0
    for rel in sorted(STUBS):
        body = STUBS[rel]
        folder = os.path.join(CONTENT_ROOT, rel)
        os.makedirs(folder, exist_ok=True)
        target = os.path.join(folder, "README.md")
        if os.path.exists(target):
            skipped += 1
            continue
        with open(target, "w", encoding="utf-8") as f:
            f.write("# Content/%s\n\n%s\n" % (rel, body))
        created += 1
    print("created %d stub README.md files, skipped %d existing" % (created, skipped))


if __name__ == "__main__":
    main()
