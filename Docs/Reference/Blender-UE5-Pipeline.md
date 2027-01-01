# Blender → UE5 Pipeline

## Scale — the classic trap

- **Blender works in metres. Unreal works in centimetres.**
  Export with FBX scale set so 1 Blender unit (1 m) = 100 UE units
  (1 m). Verify with a 1 m test cube before exporting the hull:
  import it, measure it in the editor, and only then export the boat.
- Nautilus is 320 ft (97.5 m) long. If she arrives 97.5 cm long, the
  scale is wrong. Check the number, not the look.

## FBX export settings (Blender → UE5)

- Apply transforms before export (Ctrl+A: location, rotation, scale).
- Forward: -Z forward, Up: Y up (Blender FBX default for UE).
- Smoothing: Face (not Edge) for the hull; check normals after import.
- Export one FBX per compartment, named for the compartment, plus one
  for the exterior hull. Do not export the whole boat as a single
  mesh — compartments are streamed and hidden independently.
- Collision: build simple box/capsule collision in the editor; do not
  ship the high-poly hull as collision.
- LODs: LOD0 for the walkable interior and close exterior; LOD1/2 for
  distance and for AI boats. Generate in Blender (Decimate, planar)
  or in the editor — record which, per asset.

## Naming

- Compartments: `SM_Nautilus_<Compartment>` (e.g.
  `SM_Nautilus_ControlRoom`, `SM_Nautilus_TorpedoRoom`).
- Stations inside a compartment: `<Station>_Station` meshes parented
  to the compartment, with an interaction socket named
  `Socket_<Station>` for the matching `*Station` C++ class.
- Exterior: `SM_Nautilus_Hull`, `SM_Nautilus_Sail`,
  `SM_Nautilus_Rudder`, `SM_Nautilus_Planes_Bow`,
  `SM_Nautilus_Planes_Stern`, `SM_Nautilus_Screw`.
- Materials: `M_Nautilus_Hull`, `M_Nautilus_InteriorPaint`, etc.
  Material *names* must match the editor materials created in M1.

## Nautilus exterior — procedural first pass (2026-12-24)

The current hero exterior lives in `SourceAssets/Boats/USS_Nautilus_SSN571/`
(reproducible from text scripts, no hand-edited binaries).  Layout:

```
SourceAssets/Boats/USS_Nautilus_SSN571/
  Blender/   build_nautilus_exterior.py, gen_textures.py,
             preview_nautilus.py, export_lods.py
  Original/  provenance OBJ/MTL from the deleted quick-claude zip
  Textures/  T_Nautilus_HullNumber_571.png
  Export/    Nautilus_Exterior_LOD0.blend, FBX/ (26 per-part),
             LODs/ (LOD1/LOD2 .blend), Collision/ (UCX_* OBJ)
  Renders/   hero + 8 EEVEE proof renders
```

Convention: metres, `+X` bow, `+Y` port, `+Z` up, origin midships at the
design waterline (`z = 0`); hull spans `z −6.26..+2.90 m`, overall length
98.05 m, beam 8.40 m.  Parts use the naming above (`SM_Nautilus_Hull`,
`SM_Nautilus_Sail`, `SM_Nautilus_Planes_Bow/Stern`, `SM_Nautilus_Rudder`,
`SM_Nautilus_Screw_Port/Stbd`, plus shafts/hubs/masts/deck gear/lights and the
conforming `SM_Nautilus_HullNumber_Port/Stbd` decal grids; `SM_Nautilus_Screw`
in the list above is split Port/Stbd in the actual export).

Build / verify headless (Blender 5.3.1, verified 2026-12-24):

```bash
./Tools/nautilus.sh all     # textures -> build -> renders -> export
./Tools/nautilus.sh check   # deliverables + counts
```

- `build_nautilus_exterior.py` prints a per-object report and total tris
  (LOD0: 26 meshes, 25,586 tris) and writes `Export/Nautilus_Exterior_LOD0.blend`.
- `export_lods.py` writes one FBX per part (`FBX_SCALE_UNITS`, −Z fwd / Y up,
  Face smoothing, textures embedded), Decimate LOD1 0.45 / LOD2 0.18
  (11,493 / 4,581 tris), and a 13-proxy convex collision OBJ named
  `UCX_SM_Nautilus_*`.  Blender round-trip import of `SM_Nautilus_Hull.fbx`
  reports 98.05 × 8.40 × 9.16 m — metre scale preserved.
- Live Blender MCP was also used for validation (`get_scene_info`, `look`,
  `execute_blender_code`); scripts remain the source of truth.
- **Not yet verified:** UE 5.9 import of the FBX/collision set (M1 task; see
  asset `README.md` for import notes and the current art limitations).
- Reference images are in git-ignored `Reference/OperationTrident/`.

## Re-exporting the 2015 work

The 2015 `.blend` files live on `archive/2015-legacy` (see
`MIGRATION.md`). They are reference and starting geometry, not final
art: the 2015 notes say the bow compartment mesh "ended up a huge
mess but the measurements are right" and the attack-centre file was
"getting too busy". Follow `Blender/Nautilus/EXPORT-CHECKLIST.md`.

## Tools

- Blender 5.3.1 installed on the Linux host (record version in
  `Docs/13-Setup-Guide.md` when verified).
- Optional: Blender → UE5 add-ons are a convenience, not a
  requirement. The FBX settings above are the contract; any tool
  that honours them is fine.
