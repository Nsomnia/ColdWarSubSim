# ColdWarSubSim — the UE5 project folder

This folder is the Unreal Engine 5.8 project. Open
`ColdWarSubSim.uproject` in the editor (see `../Docs/13-Setup-Guide.md`).

## Map

| Path | Contents |
|---|---|
| `ColdWarSubSim.uproject` | Project file: UE 5.8, module `ColdWarSubSim`, Water + PythonScriptPlugin enabled |
| `Config/` | `DefaultEngine.ini`, `DefaultGame.ini`, `DefaultInput.ini` (skeleton bindings) |
| `Source/ColdWarSubSim/` | The C++ module (see below) |
| `Content/Data/` | CSV data tables: submarines, torpedoes, bases, aircraft, ships, batteries, missions |
| `Content/Maps/` | Level READMEs (no `.umap` files yet — maps are built in M1) |
| `Content/Blueprints/` | Blueprint stub list mapping to C++ classes |
| `Content/Materials/` | Material notes (no `.uasset` files yet) |
| `.gitignore` | UE ignores + no-purchased-assets rule |

## Source layout

| Folder | Contents |
|---|---|
| `Core/` | GameInstance, GameMode, PlayerController, GameState, SaveGame |
| `Geo/` | Geodetic position, coordinate subsystem, origin manager, ocean/coastline/bathymetry services |
| `Time/` | Campaign clock (`GameTimeSubsystem`) |
| `Submarine/` | Boat pawn, movement, ballast, planes, propulsion, reactor, electrical, damage control, crew |
| `Stations/` | Interactable stations: helm, dive, sonar, radar, periscope, fire control, weapons, reactor, navigation, radio |
| `Weapons/` | Torpedoes, tubes, deck gun, cruise missile, depth charge |
| `AI/` | Contact manager, detection model, submarine/surface/aircraft AI, coastal batteries |
| `Campaign/` | Campaign manager, missions, patrols, crew, naval bases |
| `UI/` | HUD and station widgets |
| `Audio/` | Sonar audio component |

## Status

Skeleton, unverified in the editor. Every class is boilerplate with
`TODO` markers where implementation belongs. Do not treat any of it
as working code until M0 desktop verification passes.
