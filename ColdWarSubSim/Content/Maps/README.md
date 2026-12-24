# Content/Maps

No `.umap` files exist yet — maps are built in M1 (see
`Docs/12-Roadmap.md`). Planned maps:

| Map | Purpose |
|---|---|
| `GrotonHarbour` | M1 vertical slice: pen, docks, harbour, coastline, Nautilus surfaced + diving |
| `BalaklavaPen` | Signature underground pen theatre (Object 825 GTS) |
| `OpenOcean` | Procedural ocean test map: geodetic positioning + transit mode |
| `Transition` | Lightweight transition map for level streaming |

`DefaultEngine.ini` already points at `GrotonHarbour` as the startup
and default map; expect editor warnings about the missing map until
M1. Do not commit `.umap` files without first checking them into the
project via the editor (they are binary and must go through LFS).
