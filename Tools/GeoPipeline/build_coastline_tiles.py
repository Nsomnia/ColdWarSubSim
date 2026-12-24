#!/usr/bin/env python3
"""build_coastline_tiles.py — coastline polylines + distance fields.

ColdWarSubSim geo pipeline, step 3. STUB: the GDAL/shapely calls are
sketched as functions with TODOs; fill them in on the desktop that
has GDAL and the data (see Tools/GeoPipeline/README.md).

Usage:
    python3 build_coastline_tiles.py --geodata-dir ~/geodata --out-dir ./tiles

Pipeline:
  1. Load Natural Earth coastline polygons (GeoJSON/Shapefile).
  2. For each tile (lat/long bounds), extract the coastline polylines
     inside the tile and write them as a simple CSV/JSON the game can
     load (lat,long pairs, ordered).
  3. Rasterise a signed-distance-to-land field per tile (negative on
     land, positive at sea) as a 16-bit PNG — the ocean material uses
     it for foam and shallow-water colour (see Docs/03-World-Ocean.md).
  4. Write a manifest (tiles.json) recording dataset versions,
     licences and tile bounds. The manifest is the file that gets
     committed alongside the tiles; the raw GIS data never does.
"""
import argparse
import json
import os
import sys


def load_coastline(geodata_dir):
    # TODO: geopandas.read_file(<ne_10m_coastline shapefile/GeoJSON>).
    # Requires geopandas + shapely on the pipeline machine.
    raise NotImplementedError("TODO (M2): load Natural Earth coastline polygons")


def build_tiles(coastline, out_dir):
    # TODO: for each tile, clip polylines and rasterise the
    # signed-distance field (rasterio + scipy distance transform).
    raise NotImplementedError("TODO (M2): clip polylines and rasterise distance fields")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--geodata-dir", required=True)
    parser.add_argument("--out-dir", required=True)
    args = parser.parse_args()
    os.makedirs(args.out_dir, exist_ok=True)
    coastline = load_coastline(args.geodata_dir)
    manifest = build_tiles(coastline, args.out_dir)
    with open(os.path.join(args.out_dir, "tiles.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2)
    print(f"Wrote tiles + manifest to {args.out_dir}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
