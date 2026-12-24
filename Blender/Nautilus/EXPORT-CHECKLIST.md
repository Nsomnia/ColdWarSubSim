# Nautilus Re-Export Checklist (from the 2015 archive)

Source files are on branch `archive/2015-legacy` under
`.blend Files/USS Nautilus/`. Work from a desktop clone; never edit
the archive branch.

## Current status (2026-12-24)

A clean procedural exterior first pass already exists in
`SourceAssets/Boats/USS_Nautilus_SSN571/` (26 parts, per-part FBX, LOD1/2,
collision proxies, hero + proof renders; see that asset's `README.md`).  It
supersedes the crude quick-claude OBJ.  Items below remain relevant for the
**walkable interior compartments** and for later exterior detail passes /
re-using 2015 measurements.  The exterior item (1) is partially covered by
the procedural asset (needs UE 5.9 import verification + texture/rig pass).

1. **Exterior hull** — `.blend Files/USS Nautilus/Exterior/Boat_Main.blend`
   (mirror modifiers applied, old meshes deleted — the 6 Mar 2015
   "Hull updates" version). Also keep
   `Boat_Main_noMirrorMods_oldMeshesDeleted.blend` as the fallback.
   - [ ] Open in Blender 5.3, check for missing data / broken modifiers
   - [ ] Verify length: 320 ft / 97.5 m
   - [ ] Separate sail, rudder, bow/stern planes, screw into named objects
   - [ ] Export `SM_Nautilus_Hull` + parts per `Blender/README.md`
2. **Attack Center / Control Room** — `Attack_Center_Control_Room_Compartment.blend`
   (13.6 MB; the 2015 notes say it was "getting too busy" — split
   stairs and periscope into separate meshes on export).
   - [ ] Export stairs and periscope as separate meshes
   - [ ] Mark station sockets: helm, dive planes, periscopes, TDC, plotter
3. **Main Quarters & Galley** — `Main_Quarters_Galley_Compartment.blend`
   - [ ] Decks are the same height as the control room — verify alignment
4. **Bow Compartment** — `Bow_Compartment.blend` (crew quarters + torpedo room)
   - [ ] Measurements are right, mesh is messy (2015 note) — rebuild
         decks/walls "like a house", then wrap the pressure hull
         around them, per the 5 Mar 2015 commit message
5. **Engine Room** — `Engine_Room_Compartment.blend`
6. **Reactor Compartment** — `Reactor_Compartment.blend`
7. **Stern Compartment** — `Stern_Compartment.blend`
8. **Mk 14 torpedo** — `.blend Files/Weapons/Torpedoes/USA/Mark 14/mark14_Torpedo.blend`
   (modelled and textured Feb 2015 — the most finished asset)

## Reference to keep open while exporting

- `Reference/OperationTrident/` at the repo root (plan views, hull side
  profile, hull sections, photos — git-ignored, reference-only; formerly
  `Reference Material/Blueprints & Drawings/SSN-571/` on the 2015 archive).
- On `archive/2015-legacy` only if needed: `Reference Material/` (read-only).
- Derek's in-thread Nautilus fit (masts aft-to-forward, Mk 19 plotter,
  AN/WQC-2, 3,000 psi HPA) — see `Docs/04-Ships-Submarines.md`.
- The Submarine Force Library & Museum virtual tour
  (ussnautilus.org/virtualTour/).

## Do not re-import

- Third-party BlendSwap packs under `Models Rigs Animations/` — unaudited
  licences, mostly off-genre. Audit per asset before any use.
- The Arihant `.blend` — a different boat, reference only.
