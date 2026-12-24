# Nautilus Re-Export Checklist (from the 2015 archive)

Source files are on branch `archive/2015-legacy` under
`.blend Files/USS Nautilus/`. Work from a desktop clone; never edit
the archive branch.

## Priority order

1. **Exterior hull** — `.blend Files/USS Nautilus/Exterior/Boat_Main.blend`
   (mirror modifiers applied, old meshes deleted — the 6 Mar 2015
   "Hull updates" version). Also keep
   `Boat_Main_noMirrorMods_oldMeshesDeleted.blend` as the fallback.
   - [ ] Open in Blender 4.x, check for missing data / broken modifiers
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

- `Reference Material/Blueprints & Drawings/SSN-571/` (plan views,
  hull sections, layered PSD).
- Derek's in-thread Nautilus fit (masts aft-to-forward, Mk 19 plotter,
  AN/WQC-2, 3,000 psi HPA) — see `Docs/04-Ships-Submarines.md`.
- The Submarine Force Library & Museum virtual tour
  (ussnautilus.org/virtualTour/).

## Do not re-import

- Third-party BlendSwap packs under `Models Rigs Animations/` — unaudited
  licences, mostly off-genre. Audit per asset before any use.
- The Arihant `.blend` — a different boat, reference only.
