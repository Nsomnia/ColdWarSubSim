#!/usr/bin/env python3
"""fetch_geodata.py — check (do not download) the geo datasets.

ColdWarSubSim geo pipeline, step 1. The datasets are large and their
licences matter, so downloads are a conscious human action, not a
script side effect. This script verifies what is already on disk.

Usage:
    python3 fetch_geodata.py --geodata-dir ~/geodata

Expected layout under --geodata-dir:
    natural-earth/ne_10m_coastline.zip
    natural-earth/ne_50m_coastline.zip
    gebco/GEBCO_2024.nc            (or .tif)
    etopo/ETOPO_2022.tif           (optional alternative to GEBCO)

Exit code 0: every required dataset present.
Exit code 1: something missing — the script prints the download URL
and licence for each missing dataset (see Docs/10-Data-Sources.md).
"""
import argparse
import os
import sys

DATASETS = [
    ("natural-earth/ne_10m_coastline.zip", "Natural Earth 10m coastline",
     "Public domain", "https://www.naturalearthdata.com/downloads/10m-physical-vectors/"),
    ("natural-earth/ne_50m_coastline.zip", "Natural Earth 50m coastline",
     "Public domain", "https://www.naturalearthdata.com/downloads/50m-physical-vectors/"),
    ("gebco/GEBCO_2024.nc", "GEBCO 2024 Grid",
     "CC BY 4.0 — attribution required", "https://www.gebco.net/data_and_products/gridded_bathymetry_data/"),
]

OPTIONAL = [
    ("etopo/ETOPO_2022.tif", "ETOPO 2022",
     "Public domain (verify before shipping)", "https://www.ncei.noaa.gov/products/etopo-global-relief-model"),
]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--geodata-dir", required=True,
                        help="Folder holding the downloaded datasets (outside the repo).")
    args = parser.parse_args()

    missing = 0
    for rel, name, licence, url in DATASETS:
        path = os.path.join(args.geodata_dir, rel)
        status = "OK  " if os.path.exists(path) else "MISS"
        if status == "MISS":
            missing += 1
        print(f"[{status}] {name} ({licence})")
        print(f"       {path}")
        if status == "MISS":
            print(f"       Download: {url}")
    for rel, name, licence, url in OPTIONAL:
        path = os.path.join(args.geodata_dir, rel)
        print(f"[{'OK  ' if os.path.exists(path) else 'OPT '}] {name} (optional, {licence})")
    if missing:
        print(f"\n{missing} required dataset(s) missing. Download them, then re-run.")
        return 1
    print("\nAll required datasets present. Next: reproject/clip with GDAL — see Tools/GeoPipeline/README.md.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
