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
