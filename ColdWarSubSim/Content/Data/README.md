# Content/Data/

The game's facts, in CSV form. Every table has a `Source` column, and every figure in it needs one — if a number is approximate or source-dependent, say so in `Notes`. Do not silently pick the flattering number. Known traps (anachronisms, look-alike classes, conflicting sources) are listed in `Docs/04-Ships-Submarines.md`.

| Table | Contents |
|---|---|
| `DT_Submarines.csv` | Boats: GUPPY/Pampanito, Nautilus, Whiskey, November, and later classes |
| `DT_Torpedoes.csv` | Mk 14 / Mk 16 / Mk 37, with date gating |
| `DT_NavalBases.csv` | Groton, Norfolk, Charleston, Pearl Harbor, Holy Loch, Polyarny, Severomorsk, Gadzhiyevo, Vladivostok, Balaklava |
| `DT_Aircraft.csv` | Maritime patrol aircraft — the P-3 Orion arrives August 1962 |
| `DT_SurfaceShips.csv` | Destroyers, frigates, merchants, carriers |
| `DT_CoastalBatteries.csv` | Sopka batteries and friends (Soviet shores, from 1958) |
| `DT_CampaignMissions.csv` | Patrol assignments, flashpoints, scripted missions |

These CSVs are the source of truth the C++ systems read at runtime. Edit the CSV, not a Blueprint, when a fact changes.
