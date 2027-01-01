# Migration: 2015 Legacy → UE5 Reboot

## What was archived

On 24 November 2026 the entire 2015 tree was preserved, byte for byte,
on branch **`archive/2015-legacy`**, pointing at the last 2015 commit:

- Branch: `archive/2015-legacy`
- Commit: `2e5cfcdfb31717e350463a4804e5f5ff8fc33964` ("Update README.md",
  14 March 2015, Derek Vanee)
- History: 37 commits, 11 February – 14 March 2015
- Size: 1,233 files, ~2.0 GB

### Inventory of the archived tree (top-level folders)

| Folder | Files | What it holds |
|---|---|---|
| `Reference Material/` | 653 | SSN-571 blueprints and plan views, GUPPY/fleet-boat system diagrams (air, ballast, hydraulic, steering), NavSource and Flickr photos of Nautilus, Ohio-class and Soviet Typhoon drawings |
| `Possible Assets/` | 640 | Old Unity ocean test projects (Community Ocean / Scrawks BRDF ocean, underwater tests), third-party model packs, water-system builds |
| `Models Rigs Animations/` | 72 | Third-party BlendSwap and non-Blender models (aircraft, helicopters, surface ships, fasteners, knobs/levers) — **check each licence before reuse** |
| `gameMain/` | 33 | Unity [OLD] thermocline test project: speed-of-sound-in-water graph scripts (`CreateGraph.cs`, `EquationTest.cs`) and project settings |
| `UV Unwraps/` | 30 | UV unwraps and PSD texture work, incl. the Mk 19 plotter / nav table |
| `.blend Files/` | 25 | **The core 2015 modelling work**: Nautilus exterior hull (`Boat_Main.blend`), Attack Center / Control Room, Bow, Main Quarters & Galley, Engine Room, Reactor, Stern compartments, Mk 14 torpedo, an Arihant export |
| `UI Design/` | 18 | Compass, map and main-overview-display PSD/PNG mockups |
| `Misc or Not Yet Sorted/` | 7 | Unsorted notes and files |
| Root | 3 | `README.md` (2015 vision), `LICENSE` (GPL v2), `.gitignore`, `.gitattributes` |

The 2015 README's vision is summarised in `Docs/11-History-Legacy.md`
and its mechanics (GUPPY tutorials, crew of 12 officers + 50–100
enlisted, upgrade points, captain's log, Landlubber → Subnut difficulty)
are carried forward in `Docs/02-Game-Design.md`.

## Legacy files sat on `master` until 2026-12-23 (cleanup completed)

The cleanup described below has been performed: `master` was rewritten as an orphan branch starting at commit `41b5a47` (reboot skeleton only) and force-pushed with `--force-with-lease` on 2026-12-23. The legacy folders are no longer present on `master`; the complete 2015 tree remains on `archive/2015-legacy` (`2e5cfcd`). The original text is kept for history.

The GitHub integration used for this reboot can create branches and push
new UTF-8 files, but it **cannot delete files** and cannot create an
empty (orphan) branch. So the reboot skeleton was pushed on top of the
old `master` tree: the legacy folders listed above are still present on
`master` alongside the new
`ColdWarSubSim/`, `Docs/`, `Blender/` and `Tools/` folders. They are
inert — nothing in the new project references them — but they make the
checkout ~2 GB and will confuse anyone who opens the repo fresh.

**Do not delete them through the GitHub web UI file-by-file.** Do the
one-time cleanup below from a desktop clone. It is a single
history-rewriting operation; after it, `main` contains only the reboot.

## Desktop cleanup — make `main` contain only the reboot

> **Warning: this rewrites `main` history. Do it once, from a full clone,
> with no uncommitted work, and tell any collaborators first. The legacy
> content stays safe on `archive/2015-legacy`.**

```bash
# 1. Full clone (not --depth 1) and fetch all branches.
git clone https://github.com/Nsomnia/ColdWarSubSim.git
cd ColdWarSubSim
git fetch --all

# 2. Confirm the archive branch exists and points at the 2015 commit.
git log --oneline -1 archive/2015-legacy
#    expect: 2e5cfcd Update README.md

# 3. Create a fresh orphan branch with no history and no files.
git checkout --orphan main-clean
git rm -rf .

# 4. Check out ONLY the reboot skeleton from the current master branch.
git checkout master -- README.md MIGRATION.md CONTRIBUTING.md AGENTS.md Docs ColdWarSubSim Blender Tools Tests

# 5. Commit and replace main (force-push required — this is the rewrite).
git add -A
git commit -m "UE5 reboot skeleton (UE 5.8): docs, project, C++ boilerplate, data tables

Legacy 2015 tree preserved on archive/2015-legacy (2e5cfcd)."
git branch -M main-clean main
git push --force-with-lease origin main

# 6. In GitHub Settings > Branches, set the default branch to main,
#    then delete the old master branch (it is fully superseded).
```

After step 6, the repo is: `main` = reboot skeleton only;
`archive/2015-legacy` = the complete 2015 project. If anything goes
wrong before step 5, `git checkout main` and `git branch -D main-clean`
abandon the attempt with nothing lost.

## What to salvage from the archive (later, on desktop)

In priority order — see `Docs/Reference/Nautilus-Export-Checklist.md`:

1. `.blend Files/USS Nautilus/Exterior/Boat_Main.blend` — hull reference.
2. `.blend Files/USS Nautilus/Attack_Center_Control_Room_Compartment.blend`
   and `Main_Quarters_Galley_Compartment.blend` — interior layout.
3. `Reference Material/Blueprints & Drawings/SSN-571/` — dimensions.
4. `gameMain/Unity [OLD]/Thermocline Test Project/` — speed-of-sound
   graph logic, to be re-implemented in `Source/.../DetectionModel`.
5. `UI Design/` — compass/map mockups as UI reference only.

Do **not** re-import the third-party BlendSwap packs wholesale: their
licences were never audited, and most are off-genre (Spitfire, P-51,
motorcycle). Audit per-asset before any use.
