# Automation Test Plan

Unreal automation tests for the systems in this skeleton. No test
code exists yet — the cases below are the plan, written so the first
desktop session can implement them against the C++ classes.

## Geodetic round-trip (Geo)

- Lat/long/depth → local ENU → lat/long/depth returns the input
  within 1e-9 degrees, at Groton, at the North Pole, at the equator,
  and across the antimeridian.
- ECEF conversion matches a reference implementation (pyproj) to 1 m.
- Origin rebase: moving the origin 100 km and re-projecting a fixed
  geodetic point leaves its Unreal position unchanged within 1 cm.

## Dead reckoning (Time + Geo)

- A boat on course 090 at 20 kn for 1 simulated hour advances
  ~20 nmi east, with latitude-dependent longitude scaling correct.
- A 4-day transit at 1024x produces the same endpoint as the same
  transit computed analytically (within tide/current model tolerance).
- Event checks fire at the coarse tick (every simulated 10 min) and
  never fire twice for the same simulated instant.

## Ballast and trim (Submarine)

- Flooding main ballast from surfaced takes the boat negative;
  blowing with 3,000 psi HPA returns it to the surface within the
  design time.
- Trim tanks move the centre of gravity; the boat lists measurably
  and the dive planes can correct it.
- Emergency blow from test depth reaches the surface; the boat does
  not teleport (position integrates continuously).

## TDC solution (Stations + Weapons)

- A target on a known course/speed/range produces the textbook gyro
  angle for a 90-degree track shot.
- A solution computed from noisy bearings converges as bearing
  history accumulates (TMA).

## Detection model (AI)

- A November-class boat at 25 kn is detected at long range by a
  passive array; the same boat at 5 kn is not.
- A Whiskey on batteries at 4 kn below the layer is undetected at
  ranges where the same boat snorkelling is detected.
- Active ping detects the target and raises the pinger's own
  counter-detection probability in the same tick.

## Running the tests

In the editor: Session Frontend → Automation. Headless:
`UnrealEditor-Cmd <proj>.uproject -execcmd="Automation RunTests
ColdWarSubSim" -unattended -nullrhi -log`. Record results in
`Docs/12-Roadmap.md` per milestone.
