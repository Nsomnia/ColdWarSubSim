# 16 — Boat Dive Model & Operable Helm / Dive Stations (M1-04, M1 slice)

> **Status:** M1 vertical slice implementation, 2026-12-25, UE 5.9.0 (Linux).
> This is the *M1 stand-in* for WTR-03 hydrodynamics: a 2.5D dive/surface/
> depth-keep model in plain C++ (no UObjects) driven by the helm and dive
> stations and fed the wave surface by `UOceanManager`. When WTR-03 lands
> (NWH DWP2 per DEC-03, or a custom model) the pawn/station API below stays;
> only `SubmarineDynamics.cpp` is replaced.

## What M1-04 delivers

| Piece | File | Notes |
|---|---|---|
| Dive math (pure C++) | `Source/ColdWarSubSim/Submarine/SubmarineDynamics.h/.cpp` | Speed, heading, planes, depth-keep, ballast flood/blow state, surface riding, sea-floor clamp. No world access — tests run headless. |
| Boat | `Submarine/SubmarinePawn.h/.cpp`, `Submarine/NautilusPawn.h/.cpp` | `ASubmarinePawn` owns `FSubmarineDynamicsState`, ticks the model, moves the actor and the attached FBX parts. `ANautilusPawn` seeds SSN-571 data (24 kn submerged / 21.5 kn surfaced, 6 bow tubes, no snorkel). |
| Helm station | `Stations/HelmStation.h/.cpp` | `SetRudder` (−35..+35°), `SetSpeed` (kn), `SetCourse` (deg; the boat turns toward it at the helm rate). Orders are forwarded to the first boat in the world (or the attach parent if the station is aboard one). |
| Dive station | `Stations/DiveStation.h/.cpp` | `OrderDepth` (m), `OrderPeriscopeDepth`, `OrderSurfaced`, `OrderPlanes`. |
| Ocean sampling | `Geo/OceanManager.h/.cpp` | `SampleBoatWaveHeight(origin, yaw, halfLength, bow, stern)` — bow/stern wave queries (WTR-02). The pawn rides the mean of the two. |
| Map | `Content/Maps/M1_Nautilus.umap` | `BP_Nautilus` (pawn, root `SceneComponent`) with all 26 FBX parts + `BP_HelmStation` / `BP_DiveStation` attached, `WaterBodyOcean` + `WaterZone`. |

## Model summary

2.5D (X, Y, Z position; yaw; speed). No pitch/roll/roll-back dynamics, no
buoyancy forces — those are WTR-03. Units: state is cm / cm/s / degrees / metres.

- **Speed:** follows the ordered knots at ±1.2/1.8 kn/s; surfaced cap 21.5 kn,
  submerged cap 24 kn. Ordered 0 = all quiet (coast to stop).
- **Heading:** yaw rate = rudder/35° × 1.5°/s × steerage (0 at 0 kn, full at 6 kn).
- **Planes / depth-keep:** proportional controller (gain 12 per s, clamped to
  ±4.5 m/s × speed authority where authority = min(1, speed/10 kn)). Inside a
  ±0.25 m dead-band the planes go neutral. A flooded boat at low speed also
  sinks through neutral planes (≤1.2 m/s × (1 − authority)); the planes must
  hold it up once it has way on — that is what makes a slow boat sluggish.
- **Ballast:** auto-floods to 100 % when a dive order is active (30 %/s) and
  blows to 0 % for a surface order (40 %/s). The dive station has no manual
  ballast panel in M1.
- **Surface:** while surfaced (order = Surfaced, ballast blown) the origin is
  held at the wave surface (`ReferenceZcm + wave offset`) and follows the
  waves; a dived boat cannot rise above the surface and becomes `bOnSurface`
  when it gets there with the ballast blown.
- **Sea floor:** `SeaDepthMeters` from `UOceanManager::QueryWaterAt` depth
  clamps the origin at the floor.
- **Safety:** depth orders clamp to 200 m (test depth ≈ 213 m for the real
  boat — data: `Content/Data/DT_Submarines.csv` SSN571).

Wave heights from the Water plugin are **offsets** relative to the water
plane and are frequently negative (measured −160..+116 cm on `WTR_Spike`), so
the surface is `ReferenceZcm (0) + wave offset`, not the offset itself.

## Measured in the editor (2026-12-25, GUI editor UE 5.9.0 + MCP, PIE simulate on `/Game/Maps/M1_Nautilus`)

Flat-sea unit tests (commandlet, `-nullrhi`, exit 0):

| Test | Result |
|---|---|
| `ColdWarSubSim.Dive.PeriscopeDepth` | 6 kn surfaced → periscope depth 13.5 m in ≤120 s, settles 13.73 m, ballast 100 % |
| `ColdWarSubSim.Dive.DiveSurfaceCycle` | 16 m (16.20 m) / 25 m (25.20 m) / surface; floor clamp in a 30 m sea; surfaced cap 21.50 kn; on surface after blowing: z = wave height 37 cm, depth 0 |
| `ColdWarSubSim.Dive.RudderTurnsBoat` | rudder +35°: 30° heading change in 20 s at 10 kn; no turn at 0 kn |
| `ColdWarSubSim.Dive.PlanesNeedSpeed` | 10 s: 1 kn boat 8.55 m vs 12 kn boat 13.28 m; slow boat reaches periscope depth after 190 s (13.76 m) |

Live PIE on the real ocean (`/Game/Maps/M1_Nautilus`, `WaterBodyOcean`,
Gerstner waves), driven through the station Blueprints:

| Command | Boat state | Hull (SM_Nautilus_Hull) |
|---|---|---|
| t0 | (0, 0, −30), on surface, 0 kn | same |
| helm `SetSpeed(12)`, `SetCourse(45)`, +20 s | (8728, 2895, 69), on surface, 12.0 kn, heading 30° (turning to 45) | same |
| dive `OrderPeriscopeDepth()`, +10 s | (13610, 6644, −1390), depth **13.27 m**, ballast 100 %, heading 45° | same |
| dive `OrderDepth(30)`, +12 s | (18849, 11883, −3095), depth **29.79 m** | same |
| dive `OrderSurfaced()`, +15 s | (25398, 18432, 113), on surface, depth 0 | same |

Log digest for that editor session: **0 errors**, 4 warnings = engine startup
noise (Vulkan RHI ×2, TextureGraph, MCP EULA notice). No attach warnings.

## Not done / known gaps

- No interior, no first-person camera, no interaction keys — M1-03 (walkable
  control room) and the player controller work. The stations are operable by
  script/Blueprint; the player's `InteractWithStation` is still a stub.
- The hull is not pitched/rolled in the mesh (the model has a cosmetic
  `PitchDeg` only); no wave-driven motion for a dived boat beyond the
  surface height; no manual ballast panel, no manual plane authority
  (the depth-keep loop is authoritative).
- Buoyancy/trim forces, speed-dependent drag, turn-induced heel — WTR-03.
- `GetDepthUnderKeel` returns −1 (unknown) until GEO-02/GEO-05.
- `WTR-02` acceptance ("boat samples waves at bow/stern") is covered by
  `ColdWarSubSim.Water.BoatSamplesBowStern`; in that test the wave field at
  the origin is symmetric (bow == stern = −57.95 cm), so the swap check is
  degenerate; the boat-on-surface check (z = mean of bow/stern) is real.
- The `M1_Nautilus` map has no sky/light yet; the viewport renders black.

## Verification commands

```bash
# build
/opt/unreal-engine/Engine/Build/BatchFiles/Linux/Build.sh ColdWarSubSimEditor Linux Development \
  -Project="$PWD/ColdWarSubSim/ColdWarSubSim.uproject" -WaitMutex

# all ColdWarSubSim automation tests (headless, 11 tests)
/opt/unreal-engine/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/ColdWarSubSim/ColdWarSubSim.uproject" \
  -ExecCmds="Automation RunTests ColdWarSubSim.;Quit" -unattended -nullrhi -nosplash -stdout -FullStdOutLogOutput
```
