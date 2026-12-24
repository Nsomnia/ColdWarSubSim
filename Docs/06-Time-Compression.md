# 06 — Time Compression

## The problem

A 3,000 km transit at 20 knots takes about four days of game time.
Nobody plays four days in real time, and no engine should simulate
four days of physics at 60 frames a second. The answer is two clocks,
not one faster clock.

## Two clocks (design proposal)

### 1. Render clock — normal UE tick

The ordinary Unreal tick, with `SetGlobalTimeDilation` used only in
the **0.25x–4x** band (combat slow-motion, brief fast-forward).
`SetGlobalTimeDilation` / the `slomo` console command scales
`DeltaTime` for the whole world and is designed for that range. At
100x+ it breaks Chaos physics stability, animation, audio, Niagara
and the water simulation (wave phase is driven by game time). It is a
cinematic tool, not a simulation clock. **Do not use it for voyages.**

### 2. Campaign clock — a custom `double`

`GameTimeSubsystem` owns a `double` "seconds since campaign epoch".
Everything strategic — navigation, campaign, AI tasking, logistics,
crew fatigue, message traffic — runs on this clock. The campaign
calendar (date/time, day/night, sun position) is driven by it, not by
`DeltaTime`.

## Transit mode

At high compression (32x–4096x) the game switches to **transit mode**:

- Physics, wave rendering detail and per-frame AI are suspended.
- The submarine and contacts advance by **analytic dead reckoning in
  lat/long**: course x speed x elapsed campaign seconds, with current
  and weather as data-driven modifiers.
- Event checks run on a coarse tick (e.g. every simulated 10 minutes):
  detection rolls, random encounters, fuel/battery, message traffic,
  crew events, equipment wear.
- The player watches the chart table: position, contacts, time
  advancing. Any event (contact, detection, breakdown, message) can
  drop compression and return the player to the boat.
- On dropping back to 1x, the local ENU frame is rebuilt around the
  new geodetic position (see `Docs/03-World-Ocean.md`).

This is exactly how *Silent Service* / *Cold Waters*-style games work,
and it sidesteps every UE physics-at-scale problem.

## Compression levels (design proposal)

| Level | Rate | Mode |
|---|---|---|
| 1x | Real time | Full simulation |
| 2x / 4x | Time dilation | Full simulation, brief fast-forward |
| 8x / 32x | Campaign clock | Reduced simulation, chart view recommended |
| 128x / 512x / 1024x / 4096x | Campaign clock | Transit mode, dead reckoning + event checks |

Compression is capped by context: you cannot run 4096x in the middle
of a depth-charge attack, inside a harbour, or while a torpedo is in
the water. The game says so, and says why.

## Pause

True pause is `SetGamePaused` — time dilation 0 is clamped to a tiny
non-zero value and is not a pause. Pause freezes the render clock;
the campaign clock stops with it. The diary and log remain writable
while paused.
