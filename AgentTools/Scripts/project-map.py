#!/usr/bin/env python3
"""Token-cheap map of this repo for LLM agents (no binaries, no build output)."""
import os, sys

SKIP = {'.git', 'Binaries', 'Intermediate', 'Saved', 'DerivedDataCache', 'Build',
        'Reference', 'scratch', '__pycache__', '.venv', 'node_modules', 'Graveyard',
        'Content'}  # Content is listed by folder only; use `rtk find` for assets.
ROOT = os.getcwd()

for dirpath, dirnames, filenames in os.walk(ROOT):
    dirnames[:] = sorted(d for d in dirnames if d not in SKIP and not d.startswith('.'))
    rel = os.path.relpath(dirpath, ROOT)
    depth = 0 if rel == '.' else rel.count(os.sep) + 1
    if depth > 3:
        dirnames[:] = []
        continue
    interesting = [f for f in sorted(filenames)
                   if f.endswith(('.md', '.py', '.sh', '.json', '.ini', '.csv', '.toml', '.uproject'))
                   and f != 'README.md' or f == 'README.md']
    print(f"{'  ' * depth}{os.path.basename(dirpath) if rel != '.' else '.'}/ "
          f"{', '.join(interesting[:14])}{' …' if len(interesting) > 14 else ''}")
