# Content/Materials

No material assets exist yet — materials are created in the editor in
M1, once Oceanology is installed (its ocean material is the starting
point; do not fight it with a custom ocean material until M2 proves
the need).

Planned material work:

- Ocean surface (Oceanology) + underwater post-process (depth colour,
  exponential fog, god-ray light functions).
- Hull: grey-green / black anti-fouling, weathering, draft marks.
- Interior: painted steel, brass, bakelite, gauge faces, red night
  lighting variant.
- Coastline foam / shallow colour via the coastline distance-field
  texture (see `Docs/03-World-Ocean.md`).

Do not commit `.uasset` materials without LFS. Material *parameters*
that gameplay depends on (e.g. water clarity vs depth) are driven from
C++ (`OceanManager`), not hand-tuned per level.
