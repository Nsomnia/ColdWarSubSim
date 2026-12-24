# 10 — Data Sources & Licences

## Geography

| Dataset | Licence | Terms that matter | Download |
|---|---|---|---|
| Natural Earth coastline/land (`ne_10m_coastline`, `ne_50m_coastline`) | Public domain | No permission or attribution required (optional "Made with Natural Earth") | naturalearthdata.com |
| GEBCO 2023/2024 Grid | CC BY 4.0 | **Attribution required** in the game credits and docs | gebco.net |
| ETOPO 2022 (NOAA) | Public domain (US federal) | Not independently re-verified for this project — verify before shipping | noaa.gov |
| OpenStreetMap coastline | ODbL | Attribution + share-alike for derived *databases*. Get a licence read before shipping OSM-derived coastline data in a commercial game. Reference/authoring use until cleared | openstreetmap.org |
| NASA Blue Marble | Generally public domain | Verify the specific mosaic's terms before shipping | visibleearth.nasa.gov |

## Reference material (2015 archive)

- NavSource photo archives and Flickr photos of USS Nautilus, as
  collected in `Reference Material/` on `archive/2015-legacy`.
- SSN-571 blueprints and plan views in the same archive. **Note from
  the 2015 README:** blueprints/layouts are property of the US Navy
  or General Electric under licence in some cases — the archive's own
  wording says everything *except* blueprints or layouts may be
  reused freely. Treat blueprints as reference for modelling, not as
  shippable assets, until their status is confirmed.
- Submarine Force Library & Museum virtual tour:
  ussnautilus.org/virtualTour/ — the 2015 project's recommended
  reference for interior modelling.
- General GUPPY / fleet-boat system diagrams from maritime.org
  (`Reference Material/Blueprints & Drawings/General GUPPY/`).

## Community and history

- SubSim (subsim.com) and the project thread
  https://www.subsim.com/radioroom/showthread.php?t=218165 — see
  `Docs/11-History-Legacy.md` for the sourced history.
- All 10 Imgur images linked in the early posts of that thread were
  still returning HTTP 200 in November 2026 (IDs: iDlYDIj, i06KBcf,
  WOq08kJ, m4CSdWK, zYhsiay, 3rotCp7, wV02uE1, FO147i2, Pnh3UOA,
  Lh4VTFk on i.imgur.com). List them as live references; **do not
  hotlink them as shipped assets** — download, verify, re-host with
  permission, or link only.

## Rules

1. Raw GIS data stays out of the repo. Only processed tiles, and only
   after a licence check.
2. Every data file records its source, version and licence in its
   header (CSV `Source`/`Notes` columns, or a header comment).
3. Third-party models from the 2015 archive (BlendSwap packs etc.)
   have unaudited licences — audit per asset before any reuse.
4. Purchased marketplace content is never committed (see
   `CONTRIBUTING.md`).
