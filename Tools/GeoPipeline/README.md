# Geo Pipeline — coastline & bathymetry

Offline pipeline (GDAL / QGIS / Python). Nothing here downloads data
on its own, and no raw GIS data is committed to the repo.

## Inputs

| Dataset | Licence | Get it from |
|---|---|---|
| Natural Earth coastline/land (`ne_10m_coastline`, `ne_50m_coastline`) | Public domain | naturalearthdata.com |
| GEBCO 2023/2024 Grid | CC BY 4.0 (attribution required) | gebco.net |
| ETOPO 2022 (NOAA) | Public domain (verify before shipping) | noaa.gov |
| OpenStreetMap coastline | ODbL | openstreetmap.org — reference/authoring only until the share-alike question is cleared (see `Docs/10-Data-Sources.md`) |

Download to a folder **outside the repo**, e.g. `~/geodata/`.

## Steps

1. `fetch_geodata.py` — checks the datasets are present, prints their
   versions and licences, and verifies checksums where published.
   It does **not** download anything (run the downloads yourself so
   licences and versions are a conscious choice).
2. Reproject and clip with GDAL/QGIS: GEBCO GeoTIFF → downsampled
   global heightfield (2–4 km cells deep ocean, 500 m near coasts).
3. `build_coastline_tiles.py` — Natural Earth polygons → per-tile
   coastline polylines + signed-distance-to-land field textures for
   the ocean material's foam/shallow colour.
4. Export Landscape heightmap tiles (16-bit PNG/RAW) per region for
   hand-built theatres; keep a CPU-side GEBCO raster for
   `BathymetryService` depth queries (gameplay needs the number, not
   the rendered mesh).
5. Record every dataset version, licence and URL in
   `Docs/10-Data-Sources.md` when you add a tile set.

## Tools needed

GDAL (`gdal_translate`, `gdalwarp`), QGIS, Python 3 with
`rasterio`/`geopandas`/`shapely`. Install them on the desktop that
runs the pipeline; the VM that authored this skeleton has none of them.
