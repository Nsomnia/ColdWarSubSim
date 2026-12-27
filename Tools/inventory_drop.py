#!/usr/bin/env python3
"""inventory_drop.py — manifest a downloaded file drop (e.g. Google Drive UE4 files).

Usage:
    python3 Tools/inventory_drop.py <folder> [--out MANIFEST.md] [--hash]

Walks <folder>, prints a Markdown manifest: relative path, size,
extension, and (with --hash) SHA-256. Commit ONLY the manifest text;
the dropped binaries themselves stay local (Reference/ is git-ignored).

    python3 Tools/inventory_drop.py Reference/Drive2016-UE4 --hash --out Reference/drive2016-manifest.md

No files are moved, copied, or deleted.
"""
import argparse
import hashlib
import os
import sys
from collections import Counter


def sha256(path, chunk=1024 * 1024):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(chunk), b""):
            h.update(block)
    return h.hexdigest()


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("folder", help="Folder to inventory (read-only)")
    p.add_argument("--out", help="Also write the manifest to this path")
    p.add_argument("--hash", action="store_true", help="Include SHA-256 per file (slower)")
    args = p.parse_args(argv)

    root = os.path.abspath(args.folder)
    if not os.path.isdir(root):
        p.error(f"not a directory: {args.folder}")

    rows, exts, total = [], Counter(), 0
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames.sort()
        for name in sorted(filenames):
            full = os.path.join(dirpath, name)
            rel = os.path.relpath(full, root)
            try:
                size = os.path.getsize(full)
            except OSError:
                size = -1
            ext = os.path.splitext(name)[1].lower() or "(none)"
            exts[ext] += 1
            total += max(size, 0)
            digest = sha256(full) if args.hash else ""
            rows.append((rel, size, ext, digest))

    lines = [
        "# Drop manifest",
        "",
        f"- Source folder: `{args.folder}`",
        f"- Files: {len(rows)}  Total bytes: {total}",
        f"- By extension: {dict(exts.most_common())}",
        "",
        "| Path | Bytes | Ext | SHA-256 |",
        "|---|---|---|---|",
    ]
    for rel, size, ext, digest in rows:
        lines.append(f"| {rel} | {size} | {ext} | {digest} |")
    text = "\n".join(lines) + "\n"

    if args.out:
        with open(args.out, "w", encoding="utf-8") as f:
            f.write(text)
        print(f"Wrote {args.out} ({len(rows)} files)", file=sys.stderr)
    print(text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
