# USS Nautilus (SSN-571) — Exterior Source Asset

First-pass, production-structured exterior of USS Nautilus (SSN-571, 1954)
for ColdWarSubSim. Built procedurally with headless Blender 5.3.1 (`bpy`) so the
whole asset is reproducible from text — no hand-edited binaries.

## Quick start

```bash
./Tools/nautilus.sh all     # textures -> build -> renders -> export
./Tools/nautilus.sh check   # verify deliverables + counts
```

Or run the scripts directly:

| Step | Script | Output |
|---|---|---|
| Textures | `Blender/gen_textures.py` | `Textures/T_Nautilus_HullNumber_571.png` |
| Build | `Blender/build_nautilus_exterior.py` | `Export/Nautilus_Exterior_LOD0.blend` |
| Renders | `Blender/preview_nautilus.py` | `Renders/*.png` (hero + 8 proof shots) |
| Export | `Blender/export_lods.py` | `Export/FBX/`, `Export/LODs/`, `Export/Collision/` |

Headless invocation (no display needed):

```bash
blender -b --python SourceAssets/Boats/USS_Nautilus_SSN571/Blender/build_nautilus_exterior.py
blender -b --python SourceAssets/Boats/USS_Nautilus_SSN571/Blender/export_lods.py
```

`gen_textures.py` needs ImageMagick 7 (`magick`) on PATH. `preview_nautilus.py`
uses EEVEE and can also run against live Blender via MCP
(`execute_blender_code`); the scripts are the reproducible source of truth.

## Directory layout

```
SourceAssets/Boats/USS_Nautilus_SSN571/
├── Blender/     build, texture, preview, export scripts (all procedural)
├── Original/    provenance: crude OBJ/MTL from the quick-claude zip (replaced)
├── Textures/    T_Nautilus_HullNumber_571.png (1024x512 sRGB decal)
├── Export/
│   ├── Nautilus_Exterior_LOD0.blend   assembled 26-mesh exterior
│   ├── FBX/                           26 per-part FBX (SM_Nautilus_*.fbx)
│   ├── LODs/                          LOD1/LOD2 decimated .blend copies
│   └── Collision/                     Nautilus_Exterior_Collision.obj (UCX_*)
└── Renders/     hero + 8 EEVEE proof renders
```

## Model convention (matches `Docs/Reference/Blender-UE5-Pipeline.md`)

- **Units:** Blender metric, 1 unit = 1 m → UE ×100 cm. Length 98.05 m
  overall (97.5 m design length), beam 8.40 m, keel-to-deck 9.16 m.
- **Axes:** `+X` bow, `+Y` port, `+Z` up. Origin midships at the design
  waterline (`z = 0`). Hull sits in the water: deck top `z ≈ +2.90 m`,
  keel `z ≈ −6.26 m`, draft marks straddle the WL at both bow and stern.
- **Geometry:** superellipse cross-sections lofted through 27 blueprint-traced
  stations; flat casing with free-flooding ports; slab-sided superellipse sail
  (base half-width 1.90–2.00 m, top 1.30 m); 5-blade skewed bronze screws on
  V-struts; bow/stern planes, rudder, 9 masts/optics/bridge instruments,
  railing, fittings, nav lights.

## Part inventory (LOD0: 26 meshes, 13,552 verts, 25,586 tris)

`SM_Nautilus_` prefix on every object in `Export/FBX/`:

| Group | Parts |
|---|---|
| Pressure hull & casing | `Hull`, `Deck`, `CasingPorts`, `DraftMarks`, `HullNumber_Port`, `HullNumber_Stbd` |
| Sail & bridge | `Sail`, `Bridge`, `BridgeInstruments`, `DeckRailing` |
| Masts & sensors | `Masts`, `Masts_Details`, `Masts_Optics` |
| Control surfaces | `Planes_Bow`, `Planes_Stern`, `Rudder` |
| Propulsion | `Shaft_Port`, `Shaft_Stbd`, `PropHub_Port`, `PropHub_Stbd`, `Screw_Port`, `Screw_Stbd` |
| Deck gear & lights | `DeckFittings`, `DeckHardware`, `NavLight_Red`, `NavLight_Green` |

## Materials (15)

`M_Nautilus_Hull`, `M_Nautilus_Deck`, `M_Nautilus_Sail`, `M_Nautilus_Steel`,
`M_Nautilus_SteelDark`, `M_Nautilus_Bronze`, `M_Nautilus_Rubber`,
`M_Nautilus_Glass`, `M_Nautilus_NavLightRed`, `M_Nautilus_NavLightGreen`,
`M_Nautilus_PaintWhite`, `M_Nautilus_DraftMarks`, `M_Nautilus_Antifouling`,
`M_Nautilus_Amber`, `M_Nautilus_HullNumber` (uses the decal texture via a
MixRGB factor: dark grey hull paint → off-white numerals).

## Conforming details

- **Hull number "571"** (both flanks): 18×9 grid ray-cast onto the sail skin
  (BVH) with a 6 mm normal offset, UV-mapped to `T_Nautilus_HullNumber_571.png`.
- **Draft marks**: strips ray-cast flush onto the hull at `x ≈ +46.2` and
  `x ≈ −40.6`, both sides, light grey, following the local hull tangent.
- **Free-flooding casing ports**: dark oval ports along both casing skirts.

## Export deliverables & verification (2026-12-24)

Verified with **Blender 5.3.1** headless on Linux (`Tools/nautilus.sh all`,
exit 0):

- `Export/Nautilus_Exterior_LOD0.blend`: 26 meshes, 25,586 tris.
- `Export/FBX/`: 26 per-part FBX, UE settings (`FBX_SCALE_UNITS`, −Z fwd /
  Y up, Face smoothing, modifiers applied, textures embedded). Round-trip
  re-import check: `SM_Nautilus_Hull.fbx` → dims 98.05 × 8.40 × 9.16 m,
  x −48.75..49.30, z −6.26..2.90, 10,636 tris (metre scale preserved).
- `Export/LODs/`: LOD1 (Decimate Collapse 0.45) = 11,493 tris (44.9 %),
  LOD2 (0.18) = 4,581 tris (17.9 %).
- `Export/Collision/Nautilus_Exterior_Collision.obj`: 13 convex-hull proxies
  named `UCX_SM_Nautilus_*` (hull, casing, sail, bridge, planes, rudder,
  shafts/hubs/screws; cosmetics excluded).
- `Renders/`: `Nautilus_Exterior_Hero.png` + `01_side` … `08_bow_close`.

**Not yet verified:** import into the Unreal Engine 5.9 editor/editor
target (GUI editor has not been opened on this host yet — see `TODO.md`).
The FBX contract is checked in Blender only.

## Unreal import — verified 2026-12-24 (`M0-05`, UE 5.9.0-61469031)

Imported through the live GUI editor (Unreal MCP `execute_python` → `AssetTools.import_asset_tasks`
+ `FbxImportUI` with `convert_scene_unit=True`, `import_uniform_scale=1.0`, static mesh).
Result on disk: **51 assets** in `/Game/Meshes/Nautilus/` (5.4 MB, LFS):

| Folder | Assets | Notes |
|---|---|---|
| `Exterior/` | 26 `SM_Nautilus_*` + 12 `M_Nautilus_*` | `SM_Nautilus_Hull` bounds **9805 × 840 × 916 cm** (98.05 m × 8.40 m × 9.16 m), 10,636 tris; Sail 1009.8 × 400 × 645 cm; Deck 8100 × 505.2 × 203.3 cm; Masts 499.4 × 155 × 337 cm — scale matches the Blender contract exactly (metres → cm, X=bow). Materials imported by name; 12 of the 15 `M_Nautilus_*` names are used by parts (`Antifouling`, `Amber`, `PaintWhite` are unassigned in the source model). |
| `Collision/` | 13 `UCX_SM_Nautilus_*` | Imported from `Nautilus_Exterior_Collision.obj` with `import_uniform_scale=100`, `convert_scene_unit=False` — OBJ is metres and the default OBJ path left it 100× small; with scale 100 Hull proxy = 9805 × 840 × 916 cm, Sail/Deck/Rudder/Screw/Shaft all match the SM part bounds. |

No import errors in `ColdWarSubSim.log` (benign: OBJ keyword warnings, degenerate-tangent
warnings on the collision proxies which are never rendered). LOD1/LOD2 not imported yet
(UE LOD groups are M1-02). The parts are in the Content Browser; nothing is assembled in a
map yet (M1-02). Reproducible path: re-run the import via `Tools/EditorPython/GenerateProject.py`
once `M0-03` implements it.

## Unreal assembly — first pass 2026-12-24, hierarchy fixed 2026-12-25 (`M1-02`, partial)

`/Game/Maps/M1_Nautilus.umap` (live GUI editor via MCP): **`BP_Nautilus`**
(`ANautilusPawn` → `ASubmarinePawn`, C++ movable `SceneComponent` root) sits at
the boat coordinate frame; all 26 `SM_Nautilus_*` parts are **Movable children**
of it at relative identity (the FBX parts are modelled in absolute boat
coordinates, so relative (0,0,0) aligns them). `BP_HelmStation` and
`BP_DiveStation` are children too (at (900, ±100, 250), boat frame + offset),
so stations of one boat travel with it. Outliner folder `M1_Nautilus`.
Overall bounds **9835 × 999 × 1873 cm** (hull 9805 long; planes give the beam,
masts the height; keel z −626, mast top z +1247).

The map also has a `WaterBodyOcean` + `WaterZone` at the origin (default
`Water_Material_Ocean`, `GerstnerWaves_Ocean`), so PIE shows the boat riding
the real wave surface and diving under it — see `Docs/Design/16-Boat-Dive-Model.md`.
No sky/light yet: the editor viewport renders black until the atmosphere is
added (`M1-05`/environment pass).

`Nautilus_Pivots.csv` records each part's pivot centre (actor bounds centre in
the boat frame) and intended role (rudder yaw, bow/stern planes pitch, screws
roll, masts raise). **Not done yet:** real rotational pivots — every part's
mesh origin is the boat origin, so a hinge rotation needs a child scene
component at the pivot (or a mesh-pivot re-import). The assembly moves and
dives as one rigid body in PIE; no per-part animation yet.

## Unreal import notes (M1)

1. Import `Export/FBX/*.fbx` into `/Game/Meshes/Nautilus/Exterior/`
   (Convert Scene Unit on, import uniform scale 1.0 → metres become cm).
2. Assign the `M_Nautilus_*` materials (create them in `/Game/Materials/`
   or let the importer create them; names match).
3. Optional per-part LODs: import LOD1/LOD2 meshes and set LOD import or
   re-export from `Export/LODs/*.blend` when UE LOD groups are set up.
4. Collision: `Nautilus_Exterior_Collision.obj` objects are already named
   `UCX_SM_Nautilus_<Part>` — import alongside the matching meshes so UE
   auto-assigns simple collision, or build boxes/capsules in the editor.
5. Keep parts separate: `Hull`, `Sail`, `Planes_*`, `Rudder`, `Screw_*`
   map to gameplay/streaming (screw rotation, plane/rudder animation).

## Reference & provenance

- Reference material lives in `Reference/OperationTrident/` at repo root —
  **git-ignored**, reference-only (blueprints/photos, licences vary; never
  committed or shipped).
- `Original/` holds the crude OBJ/MTL from the initial
  `Nautilus_SSN-571_quick-claude-sonnet-5.6-model.zip` drop (now deleted),
  kept only for provenance; the procedural rebuild supersedes it.

## Known limitations / next art passes

- Exterior only; no walkable interior or station sockets yet (M1).
- No normal/roughness/AO texture maps or full UV unwrap — procedural flat
  PBR materials + one decal texture; plan a texture pass for M2.
- Masts/optics and deck gear are representative, not blueprint-exact.
- No periscope/antenna animation rig or control-surface pivots yet.
