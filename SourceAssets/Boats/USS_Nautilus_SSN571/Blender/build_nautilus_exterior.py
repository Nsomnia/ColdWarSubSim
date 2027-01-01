"""
build_nautilus_exterior.py -- procedural builder for the USS Nautilus (SSN-571)
exterior game mesh (hero LOD0), Blender 5.3, runs headless:

    blender -b --python build_nautilus_exterior.py -- [--out <dir>] [--backup <original obj>]

Why this exists
---------------
The first exterior model (SourceAssets/.../Original/Nautilus_SSN571.obj, generated
by an LLM from a matplotlib script) is a blocky loft: the hull runs bow-to-stern as
a straight extrusion of 12 hand-typed stations, the bow is a 2 m cone with the hinge
on the wrong end, the sail is a plain box, masts are single cylinders, the propellers
are sculpted lumps and nothing is UV-unwrapped or smoothed.  This script replaces it
with a watertight, smooth-shaded, UV-mapped, PBR-materialed exterior boat traced from
the 2015 SSN-571 blueprints (hull side/top/bow views) and photos.

Canonical conventions (Docs/Reference/Blender-UE5-Pipeline.md)
-----------------------------------------
* Blender metric, 1 unit = 1 m.  UE5 imports at x100 -> centimetres.
* +X = bow (forward), +Z = up, +Y = port.  Origin at midships on the design waterline;
  the hull centreline sits 2.0 m above the origin (WL = 0 -> keel ~ -4.2, deck ~ +0.4).
* Every exterior part is its own object, named SM_Nautilus_<Part> per the naming
  contract in Docs/Reference/Blender-UE5-Pipeline.md so the editor import / Blueprint sockets match.

Output (written by export step, see export_lods.py)
---------------------------------------------------
* Nautilus_Exterior_LOD0.blend  -- assembled hero model
* Exterior_FBX/<SM_...>.fbx    -- one FBX per part (Face smoothing, applied transforms)
* Collision/Collision_Nautilus.obj -- simple boxes/capsules for UCX_ import
* Renders/                     -- turntable/angle proofs
"""
import bpy, bmesh, math, os, sys
from mathutils import Vector, Matrix

# ---------------------------------------------------------------------------
# Hull definition -- traced from hull_sideView.png (3121 x 708 px, 0.03125 m/px)
# and hull_topView.png.  Each entry: x (m, + = bow), half_beam (m), z_top (m,
# relative to hull centreline), z_bot (m, relative to centreline), deck half
# width (m) of the flat casing top.
# ---------------------------------------------------------------------------
HULL_CL = -1.70       # hull vertical centreline below the design waterline (m)
LENGTH = 97.5
HALF_BEAM = 4.20
DECK_Z = 2.90          # midships casing/deck top above the design waterline (m)

# Sail (fin) constants shared by the sail loft, the bridge, the masts, the
# nav lights and the hull-number decal so everything seats on the same skin.
SAIL_Z_BASE = DECK_Z
SAIL_HEIGHT = 6.45
SAIL_TOP_Z = SAIL_Z_BASE + SAIL_HEIGHT     # 9.35 m above WL
SAIL_XC0 = 8.1
SAIL_CHORD0 = 9.9
SAIL_PLAN_P = 3.0      # planform superellipse exponent (slab-sided flanks)
# (height fraction, centre x shift, chord scale, half thickness/width)
SAIL_PROFILE = [
    (0.00, 0.00, 1.00, 1.90),
    (0.06, 0.05, 1.02, 1.98),
    (0.18, 0.10, 1.00, 2.00),
    (0.32, 0.16, 0.985, 1.94),
    (0.50, 0.24, 0.955, 1.82),
    (0.66, 0.32, 0.925, 1.68),
    (0.80, 0.40, 0.895, 1.54),
    (0.90, 0.46, 0.872, 1.43),
    (0.96, 0.50, 0.858, 1.36),
    (1.00, 0.52, 0.842, 1.30),
]

# Blueprint side elevation traced against hull_sideView.png (row 425 = design
# waterline, row 619 = keel, 0.0322 m/px): the pressure hull is nearly circular
# in section -- ~9.1 m deep at midships against an 8.4 m beam -- with a flat
# casing top at +2.9 m, a full-depth rounded "shovel" bow and an after-body
# tapering up to the shaft line (~-2.1 m) at the stern tube.
# (x, half_beam, z_top_abs, z_bot_abs) in metres relative to the waterline.
_HULL_STATIONS_ABS = [
    (-48.75, 0.13, -1.75, -2.45),
    (-48.35, 0.19, -1.35, -2.85),
    (-46.80, 0.36, -0.75, -3.45),
    (-45.20, 0.58, -0.25, -3.95),
    (-43.60, 0.90,  0.15, -4.35),
    (-41.40, 1.45,  0.55, -4.85),
    (-38.60, 2.10,  0.95, -5.35),
    (-35.20, 2.90,  1.40, -5.70),
    (-31.20, 3.55,  1.85, -5.95),
    (-26.00, 3.98,  2.30, -6.12),
    (-20.00, 4.15,  2.65, -6.20),
    (-12.00, 4.19,  2.82, -6.24),
    ( -3.00, 4.20,  2.90, -6.26),
    (  6.00, 4.20,  2.90, -6.26),
    ( 15.00, 4.20,  2.90, -6.26),
    ( 24.00, 4.17,  2.88, -6.24),
    ( 31.00, 4.08,  2.86, -6.18),
    ( 37.00, 3.92,  2.82, -6.05),
    ( 41.50, 3.60,  2.76, -5.80),
    ( 44.80, 3.10,  2.64, -5.35),
    ( 46.60, 2.65,  2.40, -4.75),
    ( 47.70, 2.22,  2.00, -4.10),
    ( 48.35, 1.85,  1.50, -3.50),
    ( 48.78, 1.45,  0.90, -2.90),
    ( 49.05, 1.00,  0.25, -2.35),
    ( 49.22, 0.55, -0.45, -1.95),
    ( 49.30, 0.18, -1.00, -1.70),
]
# station_at() returns z_top / z_bot as offsets from HULL_CL (existing callers
# add HULL_CL back): convert the absolute blueprint heights once here.
HULL_STATIONS = [(x, hb, zt - HULL_CL, zb - HULL_CL) for (x, hb, zt, zb) in _HULL_STATIONS_ABS]

# Superellipse cross-section exponents: flatter casing on top, rounder belly.
EXP_TOP = 0.72
EXP_BOT = 0.92
DECK_FRACTION = 0.58    # flat-ish deck half-width as fraction of half beam


def hull_profile(t, z_up=True):
    """Superellipse section coordinates for parameter t in [0, 1) around the
    section: returns (u_y in [-1,1], u_z in [-1,1]).  0 deg = starboard max
    beam, 90 deg = deck top, 180 = port max beam, 270 = keel."""
    a = t * 2.0 * math.pi
    c, s = math.cos(a), math.sin(a)
    e = EXP_TOP if s >= 0 else EXP_BOT
    y = math.copysign(abs(c) ** e, c)
    z = math.copysign(abs(s) ** e, s)
    # widen the flat top slightly (casing/deck) by pulling y outward near the top
    if s > 0.55:
        k = (s - 0.55) / 0.45
        y *= 1.0 + 0.10 * k * k
    return y, z


def station_at(x):
    """Interpolate (hb, zt, zb) at x with smooth (cosine-ish) interpolation."""
    st = HULL_STATIONS
    if x <= st[0][0]:
        return st[0][1], st[0][2], st[0][3]
    if x >= st[-1][0]:
        return st[-1][1], st[-1][2], st[-1][3]
    for i in range(len(st) - 1):
        if st[i][0] <= x <= st[i + 1][0]:
            a, b = st[i], st[i + 1]
            t = (x - a[0]) / (b[0] - a[0])
            t = t * t * (3 - 2 * t)            # smoothstep keeps curvature continuous
            return (a[1] + (b[1] - a[1]) * t,
                    a[2] + (b[2] - a[2]) * t,
                    a[3] + (b[3] - a[3]) * t)
    return st[-1][1], st[-1][2], st[-1][3]


def make_material(name, color, metallic=0.0, roughness=0.5, emission=None):
    m = bpy.data.materials.get(name) or bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    if bsdf is None:
        nt.nodes.clear()
        out = nt.nodes.new("ShaderNodeOutputMaterial")
        bsdf = nt.nodes.new("ShaderNodeBsdfPrincipled")
        nt.links.new(bsdf.outputs[0], out.inputs[0])
    bsdf.inputs["Base Color"].default_value = (*color, 1.0)
    bsdf.inputs["Metallic"].default_value = metallic
    bsdf.inputs["Roughness"].default_value = roughness
    if emission is not None:
        bsdf.inputs["Emission Color"].default_value = (*emission[0], 1.0)
        bsdf.inputs["Emission Strength"].default_value = emission[1]
    # keep opaque materials robust in EEVEE / UE (no accidental hashed alpha)
    if emission is None:
        bsdf.inputs["Alpha"].default_value = 1.0
        m.use_backface_culling = False
        try:
            m.surface_render_method = 'DITHERED'
        except Exception:
            pass
    m.diffuse_color = (*color, 1.0)
    m.metallic = metallic
    m.roughness = roughness
    return m


MATS = {}


def build_materials():
    # Palette: US Navy post-WWII "Measure 27" dark grey-black hull, lighter
    # antifouling red-brown not used (below WL hidden by ocean) -- keep one
    # dark deck/hull paint, small accents for detail so materials read clearly.
    MATS["hull"] = make_material("M_Nautilus_Hull", (0.035, 0.040, 0.045), 0.65, 0.36)
    MATS["deck"] = make_material("M_Nautilus_Deck", (0.045, 0.050, 0.055), 0.55, 0.48)
    MATS["sail"] = make_material("M_Nautilus_Sail", (0.032, 0.037, 0.042), 0.65, 0.34)
    MATS["metal"] = make_material("M_Nautilus_Steel", (0.38, 0.40, 0.42), 0.95, 0.30)
    MATS["darksteel"] = make_material("M_Nautilus_SteelDark", (0.10, 0.11, 0.12), 0.90, 0.42)
    MATS["bronze"] = make_material("M_Nautilus_Bronze", (0.11, 0.065, 0.028), 1.0, 0.42)
    MATS["rubber"] = make_material("M_Nautilus_Rubber", (0.02, 0.02, 0.022), 0.0, 0.75)
    MATS["glass"] = make_material("M_Nautilus_Glass", (0.02, 0.05, 0.09), 0.2, 0.06, ((0.04, 0.10, 0.16), 0.35))
    MATS["red"] = make_material("M_Nautilus_NavLightRed", (0.35, 0.02, 0.02), 0.1, 0.25, ((0.6, 0.03, 0.02), 2.5))
    MATS["green"] = make_material("M_Nautilus_NavLightGreen", (0.02, 0.30, 0.08), 0.1, 0.25, ((0.03, 0.6, 0.12), 2.5))
    MATS["white"] = make_material("M_Nautilus_PaintWhite", (0.78, 0.78, 0.74), 0.1, 0.50)
    MATS["draft"] = make_material("M_Nautilus_DraftMarks", (0.58, 0.60, 0.57), 0.0, 0.55)
    MATS["brown"] = make_material("M_Nautilus_Antifouling", (0.18, 0.06, 0.04), 0.2, 0.55)
    MATS["amber"] = make_material("M_Nautilus_Amber", (0.55, 0.28, 0.04), 0.2, 0.3, ((0.9, 0.45, 0.05), 1.5))


# ---------------------------------------------------------------------------
# Geometry helpers
# ---------------------------------------------------------------------------
def new_mesh_obj(name, bm, mat=None, smooth=True, collection=None):
    me = bpy.data.meshes.new(name)
    bm.to_mesh(me)
    bm.free()
    ob = bpy.data.objects.new(name, me)
    (collection or bpy.context.scene.collection).objects.link(ob)
    if mat is not None:
        me.materials.append(mat)
    if smooth:
        for p in me.polygons:
            p.use_smooth = True
    return ob


def box_uv(bm, scale=0.25, offset=(0.0, 0.0)):
    """Triplanar-ish box projection into UV layer 0, scaled so 1 UV unit = 4 m."""
    uv = bm.loops.layers.uv.verify()
    for f in bm.faces:
        n = f.normal
        ax = max(range(3), key=lambda i: abs(n[i]))
        for l in f.loops:
            co = l.vert.co
            if ax == 0:
                u, v = co.y, co.z
            elif ax == 1:
                u, v = co.x, co.z
            else:
                u, v = co.x, co.y
            l[uv].uv = (u * scale + offset[0], v * scale + offset[1])


def loft_sections(name, sections, mat, cap_start=True, cap_end=True, smooth=True, uv_scale=0.25):
    """Loft a list of closed rings (equal vertex count, each ring a list of
    Vector).  Returns object; UVs box projected."""
    bm = bmesh.new()
    rings = []
    for ring in sections:
        rings.append([bm.verts.new(p) for p in ring])
    n = len(rings[0])
    for i in range(len(rings) - 1):
        for j in range(n):
            a, b = rings[i][j], rings[i][(j + 1) % n]
            c, d = rings[i + 1][(j + 1) % n], rings[i + 1][j]
            bm.faces.new((a, b, c, d))
    if cap_start:
        bm.faces.new(list(reversed(rings[0])))
    if cap_end:
        bm.faces.new(rings[-1])
    bm.normal_update()
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    ob = new_mesh_obj(name, bm, mat, smooth=smooth)
    # UVs need normal info: project after normals recalculated on the mesh
    me = ob.data
    me.uv_layers.new(name="UVMap")
    uvl = me.uv_layers.active.data
    for poly in me.polygons:
        nrm = poly.normal
        ax = max(range(3), key=lambda i: abs(nrm[i]))
        for li in poly.loop_indices:
            co = me.vertices[me.loops[li].vertex_index].co
            if ax == 0:
                u, v = co.y, co.z
            elif ax == 1:
                u, v = co.x, co.z
            else:
                u, v = co.x, co.y
            uvl[li].uv = (u * uv_scale, v * uv_scale)
    return ob


def add_cylinder(bm, p0, p1, r0, r1=None, n=16, cap=True):
    """Add a cylinder/cone segment between two points into an existing bmesh."""
    if r1 is None:
        r1 = r0
    p0, p1 = Vector(p0), Vector(p1)
    axis = (p1 - p0).normalized()
    # perpendicular basis
    up = Vector((0, 0, 1)) if abs(axis.z) < 0.95 else Vector((1, 0, 0))
    a = axis.cross(up).normalized()
    b = axis.cross(a).normalized()
    ra, rb = [], []
    for i in range(n):
        ang = 2 * math.pi * i / n
        d = a * math.cos(ang) + b * math.sin(ang)
        ra.append(bm.verts.new(p0 + d * r0))
        rb.append(bm.verts.new(p1 + d * r1))
    for i in range(n):
        j = (i + 1) % n
        bm.faces.new((ra[i], ra[j], rb[j], rb[i]))
    if cap:
        bm.faces.new(list(reversed(ra)))
        bm.faces.new(rb)


def add_tube(bm, points, radius, n=12, mat=None):
    """Bent tube along a polyline (for railings, frames, guard wires)."""
    pts = [Vector(p) for p in points]
    rings = []
    for i, p in enumerate(pts):
        if i == 0:
            d = pts[1] - pts[0]
        elif i == len(pts) - 1:
            d = pts[-1] - pts[-2]
        else:
            d = pts[i + 1] - pts[i - 1]
        d = d.normalized()
        up = Vector((0, 0, 1)) if abs(d.z) < 0.95 else Vector((1, 0, 0))
        a = d.cross(up).normalized()
        b = d.cross(a).normalized()
        ring = []
        for k in range(n):
            ang = 2 * math.pi * k / n
            ring.append(bm.verts.new(p + (a * math.cos(ang) + b * math.sin(ang)) * radius))
        rings.append(ring)
    for i in range(len(rings) - 1):
        for k in range(n):
            j = (k + 1) % n
            bm.faces.new((rings[i][k], rings[i][j], rings[i + 1][j], rings[i + 1][k]))
    bm.faces.new(list(reversed(rings[0])))
    bm.faces.new(rings[-1])


def add_box(bm, center, size, rot_z=0.0, rot_y=0.0, rot_x=0.0):
    """Axis-aligned (optionally rotated) box."""
    c = Vector(center)
    sx, sy, sz = (s * 0.5 for s in size)
    M = Matrix.Rotation(rot_z, 3, 'Z') @ Matrix.Rotation(rot_y, 3, 'Y') @ Matrix.Rotation(rot_x, 3, 'X')
    vs = []
    for dx, dy, dz in ((-1, -1, -1), (1, -1, -1), (1, 1, -1), (-1, 1, -1),
                       (-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)):
        vs.append(bm.verts.new(c + M @ Vector((dx * sx, dy * sy, dz * sz))))
    for q in ((0, 3, 2, 1), (4, 5, 6, 7), (0, 1, 5, 4), (1, 2, 6, 5), (2, 3, 7, 6), (3, 0, 4, 7)):
        bm.faces.new([vs[i] for i in q])


def finish_mesh_obj(name, bm, mat, smooth=False, uv_scale=0.25):
    bm.normal_update()
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    ob = new_mesh_obj(name, bm, mat, smooth=smooth)
    me = ob.data
    me.uv_layers.new(name="UVMap")
    uvl = me.uv_layers.active.data
    for poly in me.polygons:
        nrm = poly.normal
        ax = max(range(3), key=lambda i: abs(nrm[i]))
        for li in poly.loop_indices:
            co = me.vertices[me.loops[li].vertex_index].co
            if ax == 0:
                u, v = co.y, co.z
            elif ax == 1:
                u, v = co.x, co.z
            else:
                u, v = co.x, co.y
            uvl[li].uv = (u * uv_scale, v * uv_scale)
    return ob


# ---------------------------------------------------------------------------
# Shared foil loft helper: builds a closed mesh from a list of NACA-style
# foil sections.  Each record: (px0, py0, pz0, px1, py1, pz1, chord_half,
# thickness_half, n_verts, twist).  The section is a 2D airfoil in the local
# (chord, thickness) plane placed between points p0 and p1: the chord runs
# from the trailing edge (p0 side, toward -X) to the leading edge (p1 side,
# toward +X).  Twist rotates the foil about its span axis (radians).
# Produces clean quad loops (no pinched poles) so smooth shading is clean.
# ---------------------------------------------------------------------------
def naca_thickness(u, t):
    """Half-thickness of a NACA 00xx foil at chord fraction u in [0,1]:
    t = max thickness fraction relative to chord (2 * thickness_half / chord)."""
    return 5.0 * t * (0.2969 * math.sqrt(max(u, 0.0)) - 0.1260 * u - 0.3516 * u * u
                      + 0.2843 * u ** 3 - 0.1015 * u ** 4)


def foil_ring_pts(p0, p1, chord_half, thick_half, n, twist=0.0):
    """Ring of points around a closed foil section between span stations p0
    (trailing/base, chord centre) and p1.  n must be even: upper surface
    points from TE to LE (u: 0 -> 1), then lower surface LE -> TE (u: 1 -> 0).
    Returns list of n Vectors."""
    p0 = Vector(p0); p1 = Vector(p1)
    span_dir = (p1 - p0)
    L = span_dir.length
    span_dir = span_dir / L if L > 1e-9 else Vector((0, 0, 1))
    # chord axis: world +X projected perpendicular to span
    chord_axis = Vector((1, 0, 0))
    chord_axis = chord_axis - span_dir * chord_axis.dot(span_dir)
    if chord_axis.length < 1e-6:
        chord_axis = Vector((0, 1, 0))
    chord_axis.normalize()
    thick_axis = span_dir.cross(chord_axis)
    if thick_axis.length < 1e-6:
        thick_axis = Vector((0, 0, 1))
    thick_axis.normalize()
    if twist:
        c, s = math.cos(twist), math.sin(twist)
        chord_axis, thick_axis = (chord_axis * c + thick_axis * s,
                                  thick_axis * c - chord_axis * s)
    centre = (p0 + p1) * 0.5
    chord = chord_half * 2.0
    tmax = (thick_half * 2.0) / chord
    half = n // 2
    pts = []
    us = []
    for k in range(half + 1):
        us.append(0.5 - 0.5 * math.cos(math.pi * k / half))   # cosine spacing: dense at edges
    # cosine spacing gives u from 0 to 1 at k=0..half; avoid duplicated TE/LE by
    # using the closed ring with shared endpoints only for surface continuity.
    # upper surface TE->LE, lower surface LE->TE (skip first and last duplicates)
    seq = []
    for k in range(half):
        seq.append((us[k], 1.0))
    for k in range(half, 0, -1):
        seq.append((us[k], -1.0))
    # n_extra: if n is 2*half, the LE point appears once and TE point once (closed loop)
    while len(seq) < n:
        seq.append((us[0], -1.0))
    seq = seq[:n]
    for (u, side) in seq:
        xc = (u - 0.5) * chord                    # TE at -chord/2, LE at +chord/2
        ht = naca_thickness(u, tmax) * chord + 0.012 * chord * (1.0 - u) * 0.0
        # keep a tiny minimum thickness at the trailing edge so the loop never collapses
        ht = max(ht, 0.006)
        pts.append(centre + chord_axis * xc + thick_axis * (ht * side))
    return pts


def foil_loft(name, records, mat, n=20, close_start=True, close_end=True, smooth=True, uv_scale=0.25):
    """Loft foil sections through records (p0, p1, chord_half, thick_half, twist).
    n is the ring vertex count (even)."""
    bm = bmesh.new()
    rings = []
    for (p0, p1, ch, th, tw) in records:
        pts = foil_ring_pts(p0, p1, ch, th, n, tw)
        rings.append([bm.verts.new(p) for p in pts])
    for i in range(len(rings) - 1):
        for j in range(n):
            a, b = rings[i][j], rings[i][(j + 1) % n]
            c, d = rings[i + 1][(j + 1) % n], rings[i + 1][j]
            bm.faces.new((a, b, c, d))
    if close_start:
        bm.faces.new(list(reversed(rings[0])))
    if close_end:
        bm.faces.new(rings[-1])
    bm.normal_update()
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    return finish_mesh_obj(name, bm, mat, smooth=smooth, uv_scale=uv_scale)


# ---------------------------------------------------------------------------
# Parts
# ---------------------------------------------------------------------------
def build_hull(collection):
    """Pressure hull + casing loft.  56 radial quads, stations every ~1.2 m
    midships, denser at bow/stern for smooth curvature."""
    xs = []
    # dense sampling following the station table, smooth in between
    for i in range(len(HULL_STATIONS) - 1):
        a, b = HULL_STATIONS[i][0], HULL_STATIONS[i + 1][0]
        # subdivide long spans
        span = b - a
        nsub = max(1, int(math.ceil(span / 1.25)))
        for k in range(nsub):
            xs.append(a + span * k / nsub)
    xs.append(HULL_STATIONS[-1][0])
    N = 56
    rings = []
    for x in xs:
        hb, zt, zb = station_at(x)
        ring = []
        for j in range(N):
            t = j / N
            uy, uz = hull_profile(t)
            # scale y and z independently: top half uses zt, bottom uses zb
            zc = (zt + zb) * 0.5
            zz = uz * (zt - zb) * 0.5
            # superellipse parameters are already normalised in [-1,1]
            y = uy * hb
            z = zc + zz
            ring.append(Vector((x, y, HULL_CL + z)))
        rings.append(ring)
    ob = loft_sections("SM_Nautilus_Hull", rings, MATS["hull"], cap_start=True, cap_end=True, uv_scale=0.125)
    return ob


def hull_surface_z_at(x, y_abs):
    """Top-half hull skin height at |y| = y_abs (inverse superellipse)."""
    hb, zt, zb = station_at(x)
    zc = (zt + zb) * 0.5
    hz = (zt - zb) * 0.5
    u = min(0.995, abs(y_abs) / max(hb, 1e-4))
    e = EXP_TOP
    uz = max(0.0, 1.0 - u ** (2.0 / e)) ** (e * 0.5)
    return HULL_CL + zc + uz * hz


def build_deck(collection):
    """Flat casing/deck slab on top of the hull from x=-38 to 43.5 with
    rounded edges.  Its side skirt drops down to the curved hull shoulder so
    it joins the pressure hull cleanly (no overhanging lip)."""
    bm = bmesh.new()
    xs = [(-38.0 + i * 1.5) for i in range(0, 55)]  # -38 .. 43
    rings = []
    for x in xs:
        hb, zt, zb = station_at(x)
        w = min(hb * 0.62, 2.65)
        if x < -35:
            w *= max(0.0, (x + 38.0) / 3.0) ** 0.5
        if x > 41.0:
            w *= max(0.0, (43.5 - x) / 2.5) ** 0.5
        base = HULL_CL + zt + 0.04
        hull_z = hull_surface_z_at(x, max(w * 0.97, 0.02)) - 0.08
        skirt = min(base - 0.12, hull_z)
        pts = [(-w * 0.97, skirt), (-w * 0.97, base - 0.10), (-w + 0.10, base - 0.02),
               (-w + 0.18, base), (w - 0.18, base), (w - 0.10, base - 0.02),
               (w * 0.97, base - 0.10), (w * 0.97, skirt)]
        rings.append([Vector((x, py, pz)) for py, pz in pts])
    prev = None
    for r in rings:
        vs = [bm.verts.new(p) for p in r]
        if prev is not None:
            for k in range(len(vs) - 1):
                bm.faces.new((prev[k], prev[k + 1], vs[k + 1], vs[k]))
        prev = vs
    return finish_mesh_obj("SM_Nautilus_Deck", bm, MATS["deck"], smooth=True, uv_scale=0.125)


def foil_ring(x, c, half_chord, thickness_top, thickness_bot, half_span, z0, n=28):
    """A sail/fin cross-section ring at spanwise height z0: symmetric foil
    along X (leading edge toward -X = aft? no: bow +X -> leading edge is +X),
    centred at chord centre c, with thickness scaled to the span position."""
    pts = []
    for k in range(n):
        a = 2 * math.pi * k / n
        # foil param: x along chord (NACA-like thickness distribution)
        u = (math.cos(a) + 1) * 0.5          # 0 trailing .. 1 leading
        y = math.sin(a)
        thick = (thickness_top if y >= 0 else thickness_bot) * half_span
        # thickness distribution: fuller forward
        f = 4 * u * (1 - u)
        chord = half_chord * 2 * (0.55 + 0.45 * f)
        yy = y * (1.0 if y >= 0 else 1.0) * thick * (0.6 + 0.4 * f)
        px = c + half_chord * (2 * u - 1) * (0.85 + 0.15 * f)
        pts.append(Vector((px, yy, z0)))
    return pts


def build_sail(collection):
    """Streamlined sail (fin): base sits on the casing at x~+3.2..+13.0, top
    at z = 9.35 m.  Planform is a superellipse (slab-sided flanks, rounded
    ends, per the plan view of the blueprint) lofted through SAIL_PROFILE
    which tapers chord and thickness toward the top and rakes the trailing
    edge for the bridge overhang."""
    z_base = SAIL_Z_BASE
    height = SAIL_HEIGHT
    x_center0 = SAIL_XC0
    chord0 = SAIL_CHORD0
    p = SAIL_PLAN_P
    rings = []
    n = 40
    for hf, dx, cs, hw in SAIL_PROFILE:
        z = z_base + height * hf
        c = x_center0 + dx
        half_chord = chord0 * cs * 0.5
        ring = []
        for k in range(n):
            a = 2 * math.pi * k / n
            ca, sa = math.cos(a), math.sin(a)
            xs = c + half_chord * ca
            yy = math.copysign((max(0.0, 1.0 - abs(ca) ** p)) ** (1.0 / p), sa)
            ring.append(Vector((xs, yy * hw, z)))
        rings.append(ring)
    ob = loft_sections("SM_Nautilus_Sail", rings, MATS["sail"], cap_start=False, cap_end=True, uv_scale=0.125)
    return ob


def build_stern_planes(collection):
    """Stern horizontal stabilisers (port + starboard in one mesh).  Planform
    and placement traced from the blueprint profile/top view: tapered, swept
    fins on the lower after-body around x = -42 .. -48.25, span to |y| = 4.95 m,
    centred z = -1.10 m (hull CL), slight dihedral.  Built as clean NACA foils
    lofted spanwise so the shading is smooth."""
    records = []
    # (y_abs, x_le(root), x_te, thickness_half, z_centre)
    seg = [(0.30, -41.05, -46.20, 0.145, -2.120),
           (0.90, -41.15, -46.00, 0.135, -2.105),
           (1.90, -41.55, -45.45, 0.115, -2.080),
           (3.00, -42.15, -44.85, 0.090, -2.050),
           (4.10, -42.95, -44.60, 0.062, -2.020),
           (4.80, -43.60, -44.55, 0.038, -1.995),
           (4.98, -44.05, -44.55, 0.016, -1.985)]
    for side in (1, -1):
        for (ya, xle, xte, th, zc) in seg:
            xc = (xle + xte) * 0.5
            half_chord = (xle - xte) * 0.5
            p0 = (xc, side * ya, zc)
            records.append((p0, p0, half_chord, th, 0.0))
    return foil_loft("SM_Nautilus_Planes_Stern", records, MATS["sail"], n=18, uv_scale=0.25)


def build_bow_planes(collection):
    """Bow hydroplanes: Nautilus carried them retracted into the casing at the
    bow shoulders (dashed on the blueprint at x ~ +38..+40); in the cruising
    configuration they are closed fairings inside the hull side/slit.  Model a
    slim, tapered closed fairing that follows the hull surface so the
    silhouette matches the blueprints (no extended fins)."""
    records = []
    for side in (1, -1):
        for (x, ya, th, zc) in ((36.9, 2.60, 0.10, 2.36), (39.5, 2.42, 0.10, 2.42), (40.6, 2.15, 0.05, 2.46)):
            p0 = (x, side * ya, zc)
            records.append((p0, p0, 0.55, th, 0.0))
    return foil_loft("SM_Nautilus_Planes_Bow", records, MATS["sail"], n=14, uv_scale=0.25)


def build_rudder(collection):
    """Vertical rudder at the stern: the rounded-top trapezoid of the profile
    (top z ~ +1.55 m above the WL, bottom z ~ -3.72 m), chord from x -46.1 to
    -48.95, foil thickness ~0.28 m.  Clean NACA foil lofted vertically."""
    records = []
    # (z, x_le(fwd), x_te(aft), thickness_half) - built bottom -> top
    seg = [(-3.74, -48.35, -46.45, 0.020),
           (-3.70, -48.78, -46.10, 0.060),
           (-3.20, -48.95, -45.90, 0.110),
           (-2.50, -49.02, -45.82, 0.140),
           (-1.50, -49.05, -45.80, 0.150),
           (-0.30, -49.00, -45.85, 0.148),
           (0.80, -48.88, -46.00, 0.138),
           (1.45, -48.70, -46.35, 0.115),
           (1.80, -48.45, -46.85, 0.075),
           (1.90, -48.20, -47.30, 0.030)]
    for (z, xte, xle, th) in seg:
        xc = (xle + xte) * 0.5
        hc = (xle - xte) * 0.5
        p = (xc, 0.0, z)
        records.append((p, p, hc, th, 0.0))
    return foil_loft("SM_Nautilus_Rudder", records, MATS["sail"], n=18, uv_scale=0.25)


def build_propulsors(collection):
    """Two shafts + five-bladed skewed bronze screws (port/stbd) + shaft struts.
    Traced from the blueprint: shafts leave the hull at the after shaft exits
    (x ~ -41.5, y = +-1.75, z = -1.85) and run aft/outboard to the hubs at
    x ~ -45.55 (y = +-2.55, z = -2.25); screw diameter ~3.0 m (r = 1.5 m)."""
    objs = []
    for side, nm in ((1, "Port"), (-1, "Stbd")):
        # --- shaft + stern tube boss + A-frame strut
        bm = bmesh.new()
        y_exit, z_exit = side * 1.42, -2.05
        y_hub, z_hub = side * 2.55, -2.12
        add_cylinder(bm, (-45.22, y_hub, z_hub), (-42.60, y_exit, z_exit), 0.165, 0.185, n=18)
        # stern tube fairing blister along the after-body where the shaft exits
        add_cylinder(bm, (-43.10, side * 1.10, -2.08), (-41.90, side * 1.22, -2.05), 0.26, 0.36, n=16)
        # stern tube boss just ahead of the hub
        add_cylinder(bm, (-45.50, y_hub, z_hub), (-44.70, y_hub, z_hub), 0.24, 0.30, n=18)
        # V struts forward of the screw, legs anchored in the after-body
        add_cylinder(bm, (-44.25, side * 2.08, -2.10), (-43.90, side * 0.62, -2.15), 0.070, 0.085, n=10)
        add_cylinder(bm, (-44.25, side * 2.08, -2.10), (-44.60, side * 0.30, -3.20), 0.070, 0.085, n=10)
        ob = finish_mesh_obj(f"SM_Nautilus_Shaft_{nm}", bm, MATS["darksteel"], smooth=True, uv_scale=0.5)
        objs.append(ob)

        # --- propeller hub cone
        bm = bmesh.new()
        hub0 = Vector((-45.98, y_hub, z_hub))
        hub1 = Vector((-45.12, y_hub, z_hub))
        add_cylinder(bm, hub0, hub1, 0.285, 0.335, n=20)
        add_cylinder(bm, hub0 + Vector((-0.42, 0, 0)), hub0, 0.035, 0.285, n=20)
        ob = finish_mesh_obj(f"SM_Nautilus_PropHub_{nm}", bm, MATS["bronze"], smooth=True, uv_scale=0.5)
        objs.append(ob)

        # --- 5 blades: skewed, rounded-tip paddle blades built as NACA foils
        bm = bmesh.new()
        hub_c = Vector((-45.55, y_hub, z_hub))
        r_tip = 1.50
        nblades = 5
        for b in range(nblades):
            ang = 2 * math.pi * b / nblades
            rad = Vector((0, math.cos(ang), math.sin(ang)))     # radial in YZ
            tan = Vector((0, -math.sin(ang), math.cos(ang)))    # tangential in YZ
            axx = Vector((1, 0, 0))
            # blade span sections: (r, chord_at_section_half, pitch_angle, rake_x)
            # blade chord runs tangential, thickness along X, twisted by pitch
            secs = [(0.26, 0.20, 0.95, 0.000),
                    (0.52, 0.33, 0.90, -0.030),
                    (0.82, 0.44, 0.78, -0.075),
                    (1.08, 0.47, 0.64, -0.130),
                    (1.28, 0.42, 0.50, -0.185),
                    (1.41, 0.31, 0.38, -0.230),
                    (1.48, 0.18, 0.28, -0.262),
                    (1.50, 0.06, 0.22, -0.280)]
            rings = []
            for (r, hc, pitch, rake) in secs:
                # foil plane: chord axis = tangential, thickness axis = X, twisted by pitch about radial
                ch_dir = (tan * math.cos(pitch) - axx * math.sin(pitch)).normalized()
                th_dir = (axx * math.cos(pitch) + tan * math.sin(pitch)).normalized()
                centre = hub_c + rad * r + Vector((rake, 0, 0))
                ring = []
                n = 14
                half = n // 2
                us = [0.5 - 0.5 * math.cos(math.pi * k / half) for k in range(half + 1)]
                seq = [(us[k], 1.0) for k in range(half)] + [(us[k], -1.0) for k in range(half, 0, -1)]
                chord = hc * 2.0
                tmax = 0.16 / 1.0   # blade section thickness (fraction of chord)
                for (u, sd) in seq[:n]:
                    xc = (u - 0.5) * chord
                    ht = max(naca_thickness(u, 0.15) * chord, 0.012)
                    ring.append(centre + ch_dir * xc + th_dir * (ht * sd))
                rings.append(ring)
            vr = [[bm.verts.new(p) for p in r] for r in rings]
            for i in range(len(vr) - 1):
                for j in range(14):
                    a, bb = vr[i][j], vr[i][(j + 1) % 14]
                    c, d = vr[i + 1][(j + 1) % 14], vr[i + 1][j]
                    bm.faces.new((a, bb, c, d) if side > 0 else (a, d, c, bb))
            bm.faces.new(list(reversed(vr[0])) if side > 0 else vr[0])
            bm.faces.new(vr[-1] if side > 0 else list(reversed(vr[-1])))
        ob = finish_mesh_obj(f"SM_Nautilus_Screw_{nm}", bm, MATS["bronze"], smooth=True, uv_scale=0.5)
        objs.append(ob)
    return objs


def build_masts(collection):
    """Sail masts from the blueprint profile, aft -> forward (Derek's fit,
    Docs/04-Ships-Submarines.md):
        snorkel, IFF/UHF, VLF loop, BRD-6B, BRA-19, BRA-9, BPS-5A radar,
        Type 2F attack periscope, Type 8B night periscope.
    The masts are retracted (standard surfaced cruising; the sail-top has a
    row of fairings).  We model raised periscopes + radar + ESM masts using the
    silhouette heights on hull_sideView.png (sail top z~+9.54 m; a few masts
    rise 1.5-4.3 m above the sail top).

    One mesh, material M_Nautilus_Steel; glass heads separate object so the
    periscope optics catch a highlight.
    """
    z_sail_top = SAIL_TOP_Z                  # 9.35 m
    # x positions (m): sail spans x 3.15..13.05 at root, centre 8.1.
    # on the blueprint the masts cluster aft-of-mid sail: 6.73..9.60 (mast x in original OBJ)
    # (x, height above sail top, base radius, top radius, head type)
    specs = [
        ("Mast_Snorkel",       7.05, 2.25, 0.135, 0.115, "flat"),
        ("Mast_IFF_UHF",       7.60, 2.85, 0.075, 0.065, "dipole"),
        ("Mast_VLF_Loop",      8.10, 1.70, 0.06, 0.055, "loop"),
        ("Mast_BRD6B",         8.62, 3.10, 0.085, 0.075, "flat"),
        ("Mast_BRA19",         9.12, 2.55, 0.075, 0.065, "cap"),
        ("Mast_BRA9",          9.62, 2.95, 0.085, 0.070, "cap"),
        ("Mast_BPS5A_Radar",   10.18, 2.35, 0.09, 0.075, "radar"),
        ("Mast_Type2F_Attack", 10.85, 1.65, 0.13, 0.10, "scope"),
        ("Mast_Type8B_Night",  11.60, 1.35, 0.12, 0.095, "scope"),
    ]
    bm_steel = bmesh.new()
    bm_glass = bmesh.new()
    bm_dark = bmesh.new()
    for (name, x, h, rb, rt, head) in specs:
        z0 = z_sail_top - 0.25
        z1 = z_sail_top + h
        # base fairing collar on sail top
        add_cylinder(bm_steel, (x, 0, z0), (x, 0, z0 + 0.55), rb + 0.10, rb + 0.03, n=14)
        if head == "flat":
            # rectangular-section snorkel / ESM mast: box
            add_box(bm_steel, (x, 0, (z0 + 0.3 + z1) * 0.5), (0.16, rt * 2.2, z1 - z0 - 0.3))
            # head cap box (wider)
            add_box(bm_steel, (x, 0, z1 - 0.12), (0.36, rt * 2.6, 0.28), rot_x=0.0)
            add_box(bm_dark, (x + 0.10, 0, z1 - 0.40), (0.10, rt * 1.8, 0.22))
        elif head == "dipole":
            add_cylinder(bm_steel, (x, 0, z0), (x, 0, z1), rb, rt, n=12)
            # T-bar dipole antenna
            add_box(bm_steel, (x, 0, z1), (0.05, 0.85, 0.05))
            add_box(bm_steel, (x, 0, z1 - 0.5), (0.05, 0.45, 0.045))
        elif head == "loop":
            add_cylinder(bm_steel, (x, 0, z0), (x, 0, z1 - 0.45), rb, rt, n=12)
            # VLF loop antenna: a flattened elliptical ring in the XZ plane
            ring_n = 20
            R = 0.42
            pts = []
            for k in range(ring_n + 1):
                a = 2 * math.pi * k / ring_n
                pts.append(Vector((x + R * math.cos(a) * 0.55, 0, z1 - 0.42 + R * math.sin(a) * 1.0)))
            add_tube(bm_steel, pts, 0.035, n=8)
        elif head == "cap":
            add_cylinder(bm_steel, (x, 0, z0), (x, 0, z1 - 0.25), rb, rt, n=12)
            add_cylinder(bm_steel, (x, 0, z1 - 0.25), (x, 0, z1), rt + 0.045, rt + 0.025, n=12)
            add_cylinder(bm_dark, (x, 0, z1), (x, 0, z1 + 0.08), rt * 0.7, rt * 0.5, n=10)
        elif head == "radar":
            add_cylinder(bm_steel, (x, 0, z0), (x, 0, z1 - 0.55), rb, rt, n=12)
            # AN/BPS-5A rotating antenna bar: horizontal box, slightly tilted
            add_box(bm_steel, (x, 0, z1 - 0.42), (0.20, 1.55, 0.16))
            add_box(bm_dark, (x, 0, z1 - 0.66), (0.30, 0.30, 0.12))
        elif head == "scope":
            add_cylinder(bm_steel, (x, 0, z0), (x, 0, z1 - 0.35), rb, rt, n=14)
            # periscope head: horizontal cylinder (eye piece) across Y
            add_cylinder(bm_steel, (x + 0.06, -0.24, z1 - 0.14), (x + 0.06, 0.24, z1 - 0.14), 0.085, 0.085, n=12)
            # front lens (glass) and top lens
            add_cylinder(bm_glass, (x + 0.20, 0, z1 - 0.14), (x + 0.135, 0, z1 - 0.14), 0.070, 0.075, n=12)
            add_cylinder(bm_glass, (x + 0.02, 0, z1 + 0.08), (x + 0.02, 0, z1 - 0.05), 0.05, 0.07, n=12)
    ob_steel = finish_mesh_obj("SM_Nautilus_Masts", bm_steel, MATS["metal"], smooth=True, uv_scale=0.5)
    # periscope optics share the masts mesh material set: merge glass into masts as 2nd material
    ob_glass = finish_mesh_obj("SM_Nautilus_Masts_Optics", bm_glass, MATS["glass"], smooth=True, uv_scale=0.5)
    ob_dark = finish_mesh_obj("SM_Nautilus_Masts_Details", bm_dark, MATS["rubber"], smooth=False, uv_scale=0.5)
    return [ob_steel, ob_glass, ob_dark]


def build_bridge_details(collection):
    """Sail-top bridge cockpit coaming (open bridge with spray lip), fairy
    rail, binnacle / compass repeater, bridge ladder cut into the trailing
    edge, plus the subtle bridge fairing bulge at the sail top.  All low-poly
    but reads correctly in silhouette."""
    z_top = SAIL_TOP_Z                   # 9.35
    # sail top planform (approx, after taper): chord ~8.3 m centred x~8.6, half-width ~1.6
    xc = 8.62
    bm = bmesh.new()
    # coaming: rounded rectangular wall around the bridge well, 1.1 m high
    # plan: ellipse-ish ring
    n = 32
    cx, cy = 8.75, 0.0
    rx, ry = 3.15, 1.02
    z0, z1 = z_top - 0.05, z_top + 0.95
    outer0, outer1, inner1 = [], [], []
    for k in range(n):
        a = 2 * math.pi * k / n
        c, s = math.cos(a), math.sin(a)
        # superellipse for squarer bridge
        ex = 0.75
        px = cx + rx * math.copysign(abs(c) ** ex, c)
        py = cy + ry * math.copysign(abs(s) ** ex, s)
        outer0.append(bm.verts.new((px, py, z0)))
        outer1.append(bm.verts.new((px, py, z1)))
        inner1.append(bm.verts.new((cx + (px - cx) * 0.90, cy + (py - cy) * 0.86, z1)))
    inner0 = [bm.verts.new((v.co.x * 0.0 + cx + (v.co.x - cx) * 0.90, cy + (v.co.y - cy) * 0.86, z0)) for v in outer0]
    for k in range(n):
        j = (k + 1) % n
        bm.faces.new((outer0[k], outer0[j], outer1[j], outer1[k]))
        bm.faces.new((outer1[k], outer1[j], inner1[j], inner1[k]))
        bm.faces.new((inner1[k], inner1[j], inner0[j], inner0[k]))
    # rolled spray lip on top of coaming
    lip_pts = []
    for k in range(n):
        v = outer1[k].co
        lip_pts.append((v.x, v.y, v.z + 0.04))
    # steel windshield frame posts (4) and top rail
    for ang in (0.55, 2.25, 3.6, 5.3):
        px = cx + rx * math.copysign(abs(math.cos(ang)) ** 0.75, math.cos(ang))
        py = cy + ry * math.copysign(abs(math.sin(ang)) ** 0.75, math.sin(ang))
        add_cylinder(bm, (px, py, z1 - 0.02), (px, py, z1 + 0.55), 0.035, 0.035, n=8)
    # top rail following the outer coaming at z1+0.55 (open at bow for view)
    rail = []
    for k in range(n):
        a = 2 * math.pi * k / n
        if 0.35 < a < 1.15 or 5.13 < a < 5.95:   # (arbitrary small gaps)
            pass
        c, s = math.cos(a), math.sin(a)
        rail.append((cx + rx * math.copysign(abs(c) ** 0.75, c),
                     cy + ry * math.copysign(abs(s) ** 0.75, s), z1 + 0.55))
    add_tube(bm, rail + [rail[0]], 0.03, n=8)
    ob_bridge = finish_mesh_obj("SM_Nautilus_Bridge", bm, MATS["sail"], smooth=False, uv_scale=0.25)
    # add a separate dark material for coaming? keep sail material.
    # binnacle / compass & pelorus posts on the bridge: small cylinders
    bm2 = bmesh.new()
    for (px, py, h) in ((9.95, 0.0, 0.95), (8.5, 0.55, 0.85), (8.5, -0.55, 0.85)):
        add_cylinder(bm2, (px, py, z_top + 0.05), (px, py, z_top + h), 0.13, 0.10, n=12)
        add_cylinder(bm2, (px, py, z_top + h), (px, py, z_top + h + 0.14), 0.16, 0.16, n=12)
    ob_binn = finish_mesh_obj("SM_Nautilus_BridgeInstruments", bm2, MATS["metal"], smooth=True, uv_scale=0.5)
    return [ob_bridge, ob_binn]


def build_deck_fittings(collection):
    """Deck details that read at gameplay distance: forward & aft escape
    hatch fairings, mooring cleats, the forward capstan / anchor windlass,
    the bow sonar/underwater telephone fairing, the forward & aft deck
    hatches, the jack staff, and the deck edge guard rail (portable railing
    on early boats replaced by lifelines - use the thin portable rail seen on
    the blueprint).  Kept as a few named meshes."""
    bm = bmesh.new()  # hull colour fittings
    bm_steel = bmesh.new()
    bm_deck = bmesh.new()

    def deck_z_at(x):
        hb, zt, zb = station_at(x)
        return HULL_CL + zt + 0.04

    # --- forward escape hatch trunk (x ~ +28.5): raised rounded trunk
    for (hx, sz) in ((29.0, (1.5, 1.15, 0.45)), (-27.5, (1.4, 1.05, 0.40))):
        z = deck_z_at(hx)
        add_box(bm, (hx, 0, z + sz[2] * 0.25), sz)
        # hatch lid (steel) slightly proud
        add_box(bm_steel, (hx, 0, z + sz[2] * 0.5 + 0.03), (sz[0] * 0.78, sz[1] * 0.78, 0.07))
        # hinge
        add_box(bm_steel, (hx - sz[0] * 0.40, 0, z + sz[2] * 0.5 + 0.03), (0.16, sz[1] * 0.5, 0.11))
    # --- torpedo room / forward loading hatch (square flush, x ~ 43.5) and
    #     after battery hatch x ~ -37.5
    for (hx, w) in ((42.3, 1.25), (-37.0, 1.15)):
        z = deck_z_at(hx)
        add_box(bm_steel, (hx, 0, z + 0.035), (w, w, 0.07))
        add_box(bm_steel, (hx - w * 0.5, 0, z + 0.08), (0.1, w * 0.45, 0.06))

    # --- anchor windlass / capstan on the foredeck (x ~ +45.0)
    z = deck_z_at(45.0)
    add_cylinder(bm_steel, (45.2, 0, z), (45.2, 0, z + 0.32), 0.36, 0.30, n=18)
    add_cylinder(bm_steel, (45.2, 0, z + 0.32), (45.2, 0, z + 0.50), 0.20, 0.16, n=16)
    # anchor hawse / recessed anchor pocket fairing on both bow shoulders
    for side in (1, -1):
        add_box(bm, (45.2, side * 1.72, 2.10), (1.3, 0.30, 0.55), rot_z=side * 0.50)
        # mooring cleats midships
    for mx in (36.0, 20.0, -22.0, -33.0):
        z = deck_z_at(mx)
        for side in (1, -1):
            _, zt, _ = station_at(mx)
            hb, _, _ = station_at(mx)
            wy = min(hb * 0.62, 2.65) * 0.80
            add_box(bm_deck, (mx, side * wy, z + 0.02), (0.70, 0.22, 0.14))
            add_box(bm_deck, (mx, side * wy, z + 0.10), (0.22, 0.20, 0.12))
    # --- portable railing: posts and two wires along the casing edge from
    #     x -33 to +36 (blueprint "PORTABLE RAILING")
    posts_p, posts_s = [], []
    for i in range(0, 49):
        px = -33.0 + i * 1.45
        hb, zt, zb = station_at(px)
        wy = min(hb * 0.62, 2.65) - 0.08
        z = HULL_CL + zt + 0.04
        for side, lst in ((1, posts_p), (-1, posts_s)):
            add_cylinder(bm_deck, (px, side * wy, z), (px, side * wy, z + 0.92), 0.024, 0.024, n=6)
            lst.append((px, side * wy, z + 0.92))
    for lst in (posts_p, posts_s):
        add_tube(bm_deck, [(p[0], p[1], p[2]) for p in lst], 0.018, n=6)
        add_tube(bm_deck, [(p[0], p[1], p[2] - 0.45) for p in lst], 0.014, n=6)
    # --- jack staff at bow
    z = deck_z_at(47.4)
    add_cylinder(bm_steel, (47.3, 0, z), (47.55, 0, z + 1.4), 0.03, 0.018, n=8)
    # stern light + flag staff
    zs = deck_z_at(-37.2)
    add_cylinder(bm_steel, (-37.2, 0, zs), (-37.35, 0, zs + 1.35), 0.03, 0.018, n=8)

    # --- bow: torpedo tube shutter muzzles: Nautilus has 6 bow tubes not
    #     visible externally as tubes (sonar dome recess + torpedo loading
    #     hatch). Add the torpedo tube door recess rim on the bow face as a
    #     shallow rounded panel + two bollards.
    # --- periscope well / bridge fairing lump on sail already handled.
    bm.normal_update(); bm_steel.normal_update(); bm_deck.normal_update()
    return [finish_mesh_obj("SM_Nautilus_DeckFittings", bm, MATS["sail"], smooth=False, uv_scale=0.5),
            finish_mesh_obj("SM_Nautilus_DeckHardware", bm_steel, MATS["metal"], smooth=True, uv_scale=0.5),
            finish_mesh_obj("SM_Nautilus_DeckRailing", bm_deck, MATS["deck"], smooth=True, uv_scale=0.5)]


def build_small_details(collection):
    """Small silhouettes: draft marks (painted hull numerals = flat strips),
    hull number '571' plates (as thin mesh quads on sail sides with UVs for
    the number texture), navigation lights (port red, starboard green, mast
    white), degaussing cable run, forward and aft sonar windows."""
    objs = []
    # --- nav lights on sail sides
    bm_r = bmesh.new(); bm_g = bmesh.new()
    nx_n, nz_n = 11.0, 8.35
    hw_n = sail_half_width(nx_n, nz_n)
    for (bmx, side) in ((bm_r, 1), (bm_g, -1)):
        # teardrop running light on the sail shoulder: short axis-aligned capsule
        add_cylinder(bmx, (nx_n - 0.16, side * (hw_n + 0.02), nz_n),
                     (nx_n + 0.16, side * (hw_n + 0.02), nz_n), 0.065, 0.065, n=10)
        add_cylinder(bmx, (nx_n - 0.20, side * (hw_n + 0.02), nz_n),
                     (nx_n - 0.14, side * (hw_n + 0.02), nz_n), 0.025, 0.065, n=10)
        add_cylinder(bmx, (nx_n + 0.14, side * (hw_n + 0.02), nz_n),
                     (nx_n + 0.20, side * (hw_n + 0.02), nz_n), 0.065, 0.025, n=10)
    objs.append(finish_mesh_obj("SM_Nautilus_NavLight_Red", bm_r, MATS["red"], smooth=True, uv_scale=0.5))
    objs.append(finish_mesh_obj("SM_Nautilus_NavLight_Green", bm_g, MATS["green"], smooth=True, uv_scale=0.5))
    # --- draft marks: short horizontal strips at bow & stern on both sides,
    #     projected onto the actual hull skin with a BVH ray-cast so each strip
    #     sits flush and follows the hull's local tangent.
    from mathutils.bvhtree import BVHTree
    hull_ob = bpy.data.objects.get("SM_Nautilus_Hull")
    hull_bvh = BVHTree.FromObject(hull_ob, bpy.context.evaluated_depsgraph_get()) if hull_ob is not None else None
    bm = bmesh.new()

    def hull_y_at(xx, zz, side):
        if hull_bvh is None:
            return None
        hit = hull_bvh.ray_cast(Vector((xx, side * 6.0, zz)), Vector((0.0, -side, 0.0)), 12.0)
        return hit[0].y if hit[0] is not None else None

    for (x, z_top) in ((46.2, 1.25), (-40.6, 0.55)):
        for side in (1, -1):
            for k in range(5):
                zz = z_top - k * 0.42
                ya = hull_y_at(x - 0.30, zz, side)
                yb = hull_y_at(x, zz, side)
                yc = hull_y_at(x + 0.30, zz, side)
                if ya is None or yb is None or yc is None:
                    continue
                slope = (yc - ya) / 0.60
                add_box(bm, (x, yb + side * 0.002, zz), (0.75, 0.004, 0.055), rot_z=math.atan2(slope, 1.0))
    objs.append(finish_mesh_obj("SM_Nautilus_DraftMarks", bm, MATS["draft"], smooth=False, uv_scale=0.5))

    # --- free-flooding ports: the row of small dark oval limber holes along the
    #     casing side on both beams (the "0 0 0" row on the blueprint profile).
    bm = bmesh.new()
    px = -28.0
    while px <= 40.0:
        hb, zt, zb = station_at(px)
        w = min(hb * 0.62, 2.65) * 0.97
        if w > 0.6:
            for side in (1, -1):
                add_box(bm, (px, side * (w + 0.003), 2.60), (0.34, 0.012, 0.085))
        px += 2.35
    objs.append(finish_mesh_obj("SM_Nautilus_CasingPorts", bm, MATS["rubber"], smooth=False, uv_scale=0.5))

    # --- hull number plates: 571 on both sides of the sail, mapped to the
    #     number texture (UV 0..1 rectangular quads just proud of the sail skin)
    objs.append(build_number_plate("SM_Nautilus_HullNumber_Port", 1))
    objs.append(build_number_plate("SM_Nautilus_HullNumber_Stbd", -1))
    return objs


def sail_half_width(x, z):
    """Sail half-width at position x and height z from SAIL_PROFILE and the
    superellipse planform in build_sail."""
    hf = max(0.0, min(1.0, (z - SAIL_Z_BASE) / SAIL_HEIGHT))
    prof = SAIL_PROFILE
    hw, cs, dx = prof[-1][3], prof[-1][2], prof[-1][1]
    for i in range(len(prof) - 1):
        if prof[i][0] <= hf <= prof[i + 1][0]:
            t = (hf - prof[i][0]) / (prof[i + 1][0] - prof[i][0])
            hw = prof[i][3] + (prof[i + 1][3] - prof[i][3]) * t
            cs = prof[i][2] + (prof[i + 1][2] - prof[i][2]) * t
            dx = prof[i][1] + (prof[i + 1][1] - prof[i][1]) * t
            break
    xc = SAIL_XC0 + dx
    half_chord = SAIL_CHORD0 * cs * 0.5
    un = abs(x - xc) / half_chord
    if un >= 1.0:
        return 0.0
    return hw * (1.0 - un ** SAIL_PLAN_P) ** (1.0 / SAIL_PLAN_P)


def build_number_plate(name, side):
    """Hull number '571' decal: a conforming grid patch that follows the sail
    skin (BVH ray-cast against SM_Nautilus_Sail, lifted 6 mm along the local
    surface normal) carrying T_Nautilus_HullNumber_571.png.  side=+1 -> port
    (+Y), side=-1 -> starboard (-Y)."""
    from mathutils.bvhtree import BVHTree
    zc = 7.05
    w, h = 2.90, 1.45          # 2:1 -> matches the 1024x512 texture exactly
    cx = 9.90                  # on the flat flank, clear of the leading edge
    sail_ob = bpy.data.objects.get("SM_Nautilus_Sail")
    bvh = BVHTree.FromObject(sail_ob, bpy.context.evaluated_depsgraph_get()) if sail_ob is not None else None
    nx, nz = 18, 9
    grid = []
    for iz in range(nz + 1):
        row = []
        zz = zc - h * 0.5 + h * iz / nz
        for ix in range(nx + 1):
            xx = cx - w * 0.5 + w * ix / nx
            yy = sail_half_width(xx, zz)
            p = Vector((xx, side * (yy + 0.006), zz))
            if bvh is not None:
                hit = bvh.ray_cast(Vector((xx, side * 4.0, zz)), Vector((0.0, -side, 0.0)), 8.0)
                if hit[0] is not None:
                    nrm = hit[1].normalized()
                    if nrm.y * side < 0.30:
                        nrm = Vector((0.0, float(side), 0.0))
                    p = hit[0] + nrm * 0.006
            row.append(p)
        grid.append(row)
    bm = bmesh.new()
    uv = bm.loops.layers.uv.verify()
    vgrid = [[bm.verts.new(p) for p in row] for row in grid]
    for iz in range(nz):
        for ix in range(nx):
            v00, v01 = vgrid[iz][ix], vgrid[iz][ix + 1]
            v10, v11 = vgrid[iz + 1][ix], vgrid[iz + 1][ix + 1]
            # winding so the normal faces outward (toward +side * Y)
            f = bm.faces.new((v00, v01, v11, v10) if side > 0 else (v00, v10, v11, v01))
            for l in f.loops:
                co = l.vert.co
                uu = (co.x - (cx - w * 0.5)) / w
                vv = (co.z - (zc - h * 0.5)) / h
                # text reads left-to-right from the viewer's side
                l[uv].uv = (1.0 - uu if side > 0 else uu, vv)
    bm.normal_update()
    bm.faces.ensure_lookup_table()
    if len(bm.faces) and bm.faces[0].normal.y * side < 0:
        bmesh.ops.reverse_faces(bm, faces=bm.faces)
    me = bpy.data.meshes.new(name)
    bm.to_mesh(me); bm.free()
    ob = bpy.data.objects.new(name, me)
    bpy.context.scene.collection.objects.link(ob)
    mat = bpy.data.materials.get("M_Nautilus_HullNumber") or bpy.data.materials.new("M_Nautilus_HullNumber")
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = next(n for n in nt.nodes if n.type == 'BSDF_PRINCIPLED')
    tex_node = nt.nodes.get("NumberTexture")
    if tex_node is None:
        tex_node = nt.nodes.new("ShaderNodeTexImage"); tex_node.name = "NumberTexture"
        img = None
        for p in (os.path.join(TEXTURE_DIR, "T_Nautilus_HullNumber_571.png"),):
            if os.path.exists(p):
                img = bpy.data.images.load(p, check_existing=True)
        if img:
            tex_node.image = img
            # decal texture is grayscale (black bg, white digits).  Mix it
            # toward the hull paint colour: black -> hull paint, white -> off-white.
            mix = nt.nodes.new("ShaderNodeMixRGB")
            mix.blend_type = 'MIX'
            nt.links.new(tex_node.outputs["Color"], mix.inputs["Fac"])
            mix.inputs["Color1"].default_value = (0.032, 0.037, 0.042, 1.0)     # hull paint (linear)
            mix.inputs["Color2"].default_value = (0.78, 0.78, 0.74, 1.0)        # painted numerals
            nt.links.new(mix.outputs["Color"], bsdf.inputs["Base Color"])
        bsdf.inputs["Roughness"].default_value = MATS["sail"].node_tree.nodes.get("Principled BSDF").inputs["Roughness"].default_value
        bsdf.inputs["Metallic"].default_value = MATS["sail"].node_tree.nodes.get("Principled BSDF").inputs["Metallic"].default_value
        bsdf.inputs["Alpha"].default_value = 1.0
        bsdf.inputs["Specular IOR Level"].default_value = 0.5
        try:
            mat.surface_render_method = 'DITHERED'
        except Exception:
            pass
        mat.use_backface_culling = False
    me.materials.append(mat)
    for p in me.polygons:
        p.use_smooth = True
    return ob

# ---------------------------------------------------------------------------
# Assembly, stats, export
# ---------------------------------------------------------------------------
def collection_get(name, parent=None):
    c = bpy.data.collections.get(name)
    if c is None:
        c = bpy.data.collections.new(name)
        (parent or bpy.context.scene.collection).children.link(c)
    return c


def clean_scene():
    for o in list(bpy.data.objects):
        bpy.data.objects.remove(o, do_unlink=True)
    for m in list(bpy.data.meshes):
        if m.users == 0:
            bpy.data.meshes.remove(m)
    for c in list(bpy.data.collections):
        bpy.data.collections.remove(c)
    for m in list(bpy.data.materials):
        bpy.data.materials.remove(m)


def describe(objs):
    total_v = total_f = total_t = 0
    print("\n=== OBJECT REPORT ===")
    for ob in objs:
        me = ob.data
        vs = len(me.vertices); fs = len(me.polygons)
        ts = sum(len(p.vertices) - 2 for p in me.polygons)
        total_v += vs; total_f += fs; total_t += ts
        bb = [ob.matrix_world @ Vector(c) for c in ob.bound_box]
        xs = [p.x for p in bb]; ys = [p.y for p in bb]; zs = [p.z for p in bb]
        print(f"{ob.name:34s} v={vs:5d} f={fs:5d} tris={ts:5d}  "
              f"x[{min(xs):6.2f},{max(xs):6.2f}] y[{min(ys):5.2f},{max(ys):5.2f}] z[{min(zs):5.2f},{max(zs):5.2f}] "
              f"mat={me.materials[0].name if me.materials else '-'}")
    print(f"TOTAL v={total_v} f={total_f} tris={total_t}")
    return total_t


def main():
    global TEXTURE_DIR
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    here = os.path.dirname(os.path.abspath(__file__))
    project_dir = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(here))))
    TEXTURE_DIR = os.path.join(os.path.dirname(here), "Textures")
    outdir = os.path.join(os.path.dirname(here), "Export")

    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    scene.unit_settings.system = 'METRIC'
    scene.unit_settings.scale_length = 1.0
    build_materials()
    col = collection_get("Nautilus_Exterior")
    hull = build_hull(col)
    deck = build_deck(col)
    sail = build_sail(col)
    planes = build_stern_planes(col)
    bowp = build_bow_planes(col)
    rud = build_rudder(col)
    props = build_propulsors(col)
    masts = build_masts(col)
    bridge = build_bridge_details(col)
    fits = build_deck_fittings(col)
    details = build_small_details(col)
    all_objs = [o for o in bpy.data.objects if o.type == 'MESH']
    tris = describe(all_objs)
    # save assembled blend
    blend_path = os.path.join(outdir, "Nautilus_Exterior_LOD0.blend")
    os.makedirs(outdir, exist_ok=True)
    bpy.ops.wm.save_as_mainfile(filepath=blend_path)
    print("SAVED", blend_path)


TEXTURE_DIR = ""
if __name__ == "__main__":
    main()
