# Content/Blueprints

Blueprints are presentation and wiring on top of the C++ classes in
`Source/ColdWarSubSim/`. The planned list below is created as empty stub
Blueprints by `Tools/EditorPython/GenerateProject.py` (run it once after a
successful C++ build); until then no `.uasset` Blueprint files exist.
Do not create Blueprints that duplicate C++ logic.

| Blueprint (planned) | C++ parent |
|---|---|
| `BP_Nautilus` | `ANautilusPawn` |
| `BP_SubmarineBase` | `ASubmarinePawn` |
| `BP_PlayerController` | `AColdWarPlayerController` |
| `BP_GameMode` | `AColdWarGameMode` |
| `BP_HUD` | `AColdWarHUD` |
| `BP_MainMenuGameMode` | `AMainMenuGameMode` |
| `BP_MainMenuHUD` | `AMainMenuHUD` |
| `BP_HelmStation` / `BP_DiveStation` / `BP_SonarStation` / `BP_RadarStation` / `BP_PeriscopeStation` / `BP_FireControlStation` / `BP_WeaponsStation` / `BP_ReactorStation` / `BP_NavigationStation` / `BP_RadioStation` | Matching `*Station` classes |
| `BP_Torpedo_Mk14` / `BP_Torpedo_Mk16` / `BP_Torpedo_Mk37` | `ATorpedoActor` |
| `BP_CoastalBattery` | `ACoastalBatteryActor` |
| `WBP_Sonar` / `WBP_Chart` / `WBP_Helm` / `WBP_Crew` | Matching `U*Widget` classes |
| `BP_Ocean` | Oceanology ocean actor (once the plugin is installed) |

Naming rule: `BP_` for actors, `WBP_` for widgets, always with the C++
parent named in the Blueprint's description.
