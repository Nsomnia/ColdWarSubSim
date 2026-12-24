# 07 — Audio & Visual

## Visual direction (design proposal)

- **Above water:** grey-green North Atlantic, low sun, weather that
  changes the sea state and the mood. Oceanology's storm modes and
  foam/shoreline systems carry this; the built-in Water plugin is the
  vertical-slice stand-in only.
- **Below water:** the world goes dark blue-green with depth, light
  shafts near the surface (Oceanology's underwater god rays and
  caustics), a custom post-process volume for depth-based colour and
  exponential fog. At periscope depth the world is a green disc; at
  700 ft it is black with instrument light.
- **Inside the boat:** warm tungsten light, brass and grey-green
  paint, condensation, clutter that says "105 men live here". The
  2015 Blender interiors are the reference for layout; they are not
  final art.
- **Night:** red lighting at action stations, as it was. The periscope
  night scope (Type 8B) is a different, grainier world.

## Sonar displays

Sonar is the game's second screen: broadband waterfall, narrowband
tonal lines, bearing-time recorder. These are diegetic UI — drawn on
in-world screens and repeated in a fullscreen station view. A contact
is a line that gets stronger, not a red triangle. Classification comes
from tonals and behaviour, and can be wrong.

## Audio (design proposal)

- **The boat:** reactor hum, turbine whine, ventilation, footsteps on
  steel decks, hatch dogs, the 1MC, the diving alarm, the clank of a
  torpedo loading. Silence is a game state — rig for silent running
  and the boat goes quiet, and so does the mix.
- **The sea:** flow noise proportional to speed (the player hears
  their own noise, which is the point), biologics, distant shipping
  on the hydrophones, the crack of a distant depth charge arriving
  through the hull.
- **Sonar audio:** the hydrophone feed is a real gameplay channel —
  turn it up and listen. Bearing, tonals, cavitation, the whine of an
  incoming torpedo. Headphones recommended, and the game should say so.
- **Voice:** crew callouts (sonar reports, helm acknowledges) as
  audio, not just text. Full voice acting is a late-milestone
  decision; placeholder callouts are text-to-speech or recorded
  scratch, clearly marked.

## Performance notes

- Ocean rendering is the frame-rate risk. Oceanology's quadtree
  ocean and LOD are the mitigation; deep-ocean tiles stay low
  resolution (see `Docs/03-World-Ocean.md`).
- The interior is a separate, dense scene: keep the boat and the
  ocean as separate streaming concerns, and never render the full
  ocean at full detail from inside the control room.
