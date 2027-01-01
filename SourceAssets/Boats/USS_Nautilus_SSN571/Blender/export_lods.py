"""
export_lods.py -- export the assembled Nautilus exterior for Unreal Engine 5.

Usage (headless):
    blender -b --python export_lods.py [-- <Export dir>]

Input:  <Export>/Nautilus_Exterior_LOD0.blend (from build_nautilus_exterior.py)
Output:
  FBX/        one FBX per mesh part (SM_Nautilus_*.fbx), UE-friendly settings:
              1 Blender metre = 100 UE cm (FBX_SCALE_UNITS), -Z forward / Y up,
              Face smoothing, modifiers applied, textures embedded for the
              hull-number plates.
  LODs/       Nautilus_Exterior_LOD1.blend (Decimate 0.45) and
              Nautilus_Exterior_LOD2.blend (Decimate 0.18) with tri counts.
  Collision/  Nautilus_Exterior_Collision.obj -- low-poly convex-hull proxies
              for the major solid volumes only (hull, sail, casing, control
              surfaces, screws/hubs), ready to become UCX_ collision in UE.

Pipeline contract (see Docs/Reference/Blender-UE5-Pipeline.md):
  units metres, +X bow, +Y port, +Z up, origin midships at the design
  waterline (z = 0).  Do NOT export the boat as one mesh -- gameplay streams
  and hides parts independently.
"""
import os
import sys

import bmesh
import bpy
from mathutils import Vector

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
here = os.path.dirname(os.path.abspath(__file__))
export_dir = argv[0] if argv else os.path.join(os.path.dirname(here), "Export")
export_dir = os.path.abspath(export_dir)
lod0_blend = os.path.join(export_dir, "Nautilus_Exterior_LOD0.blend")
fbx_dir = os.path.join(export_dir, "FBX")
lod_dir = os.path.join(export_dir, "LODs")
col_dir = os.path.join(export_dir, "Collision")
for d in (fbx_dir, lod_dir, col_dir):
    os.makedirs(d, exist_ok=True)

# LOD decimation ratios (Collapse modifier, applied destructively per copy).
LOD_RATIOS = {"LOD1": 0.45, "LOD2": 0.18}

# Parts that get simple convex-hull collision proxies.  Thin cosmetics
# (railings, masts, lights, decals, draft marks) are deliberately excluded.
COLLISION_PARTS = [
    "SM_Nautilus_Hull",
    "SM_Nautilus_Deck",
    "SM_Nautilus_Sail",
    "SM_Nautilus_Bridge",
    "SM_Nautilus_Planes_Bow",
    "SM_Nautilus_Planes_Stern",
    "SM_Nautilus_Rudder",
    "SM_Nautilus_PropHub_Port",
    "SM_Nautilus_PropHub_Stbd",
    "SM_Nautilus_Screw_Port",
    "SM_Nautilus_Screw_Stbd",
    "SM_Nautilus_Shaft_Port",
    "SM_Nautilus_Shaft_Stbd",
]


def mesh_objects():
    return sorted(
        [o for o in bpy.data.objects if o.type == "MESH" and not o.hide_render],
        key=lambda o: o.name,
    )


def total_tris(objs=None):
    objs = objs or mesh_objects()
    dg = bpy.context.evaluated_depsgraph_get()
    n = 0
    for ob in objs:
        ev = ob.evaluated_get(dg)
        me = ev.to_mesh()
        me.calc_loop_triangles()
        n += len(me.loop_triangles)
        ev.to_mesh_clear()
    return n


def export_fbx_per_part():
    objs = mesh_objects()
    for ob in bpy.data.objects:
        ob.select_set(False)
    for ob in objs:
        ob.select_set(True)
        bpy.context.view_layer.objects.active = ob
        path = os.path.join(fbx_dir, ob.name + ".fbx")
        bpy.ops.export_scene.fbx(
            filepath=path,
            use_selection=True,
            object_types={"MESH"},
            use_mesh_modifiers=True,
            mesh_smooth_type="FACE",
            use_tspace=False,
            axis_forward="-Z",
            axis_up="Y",
            global_scale=1.0,
            apply_unit_scale=True,
            apply_scale_options="FBX_SCALE_UNITS",
            use_space_transform=True,
            bake_space_transform=False,
            path_mode="COPY",
            embed_textures=True,
            bake_anim=False,
        )
        ob.select_set(False)
    print(f"FBX: {len(objs)} per-part files -> {fbx_dir}")


def save_decimated_lods():
    base_objs = mesh_objects()
    tris0 = total_tris(base_objs)
    for lod_name, ratio in LOD_RATIOS.items():
        bpy.ops.wm.open_mainfile(filepath=lod0_blend)
        for ob in mesh_objects():
            me = ob.data
            tris = len(me.polygons)
            if tris < 6:
                continue
            mod = ob.modifiers.new("LOD_Decimate", "DECIMATE")
            mod.decimate_type = "COLLAPSE"
            mod.ratio = ratio
            mod.use_collapse_triangulate = True
        for ob in mesh_objects():
            bpy.context.view_layer.objects.active = ob
            for mod in list(ob.modifiers):
                try:
                    bpy.ops.object.modifier_apply(modifier=mod.name)
                except Exception as exc:  # pragma: no cover - diagnostic
                    print("WARN modifier apply", ob.name, mod.name, exc)
        tris = total_tris()
        path = os.path.join(lod_dir, f"Nautilus_Exterior_{lod_name}.blend")
        bpy.ops.wm.save_as_mainfile(filepath=path)
        print(f"{lod_name}: ratio {ratio} -> {tris} tris (LOD0 {tris0}) "
              f"({100.0 * tris / max(tris0, 1):.1f}%) saved {path}")


def export_collision():
    bpy.ops.wm.open_mainfile(filepath=lod0_blend)
    proxies = []
    for name in COLLISION_PARTS:
        src = bpy.data.objects.get(name)
        if src is None:
            print("WARN collision part missing:", name)
            continue
        bm = bmesh.new()
        bm.from_mesh(src.data)
        # convex hull of all vertices gives a tight solid game-collision volume
        hull = bmesh.ops.convex_hull(bm, input=list(bm.verts), use_existing_faces=False)
        # drop interior/unused geometry left by convex_hull
        geom_unused = hull.get("geom_unused", []) + hull.get("geom_interior", [])
        for g in geom_unused:
            if isinstance(g, bmesh.types.BMVert) and g.is_valid:
                bm.verts.remove(g)
        bmesh.ops.triangulate(bm, faces=list(bm.faces))
        me = bpy.data.meshes.new("UCX_" + name)
        bm.to_mesh(me)
        bm.free()
        ob = bpy.data.objects.new("UCX_" + name, me)
        bpy.context.scene.collection.objects.link(ob)
        proxies.append(ob)
    for ob in bpy.data.objects:
        ob.select_set(False)
    for ob in proxies:
        ob.select_set(True)
    bpy.context.view_layer.objects.active = proxies[0] if proxies else None
    out = os.path.join(col_dir, "Nautilus_Exterior_Collision.obj")
    bpy.ops.wm.obj_export(
        filepath=out,
        export_selected_objects=True,
        export_materials=False,
        export_triangulated_mesh=True,
        forward_axis="Y",
        up_axis="Z",
        global_scale=1.0,
    )
    print(f"Collision: {len(proxies)} convex proxies -> {out}")


def main():
    bpy.ops.wm.open_mainfile(filepath=lod0_blend)
    tris0 = total_tris()
    print(f"LOD0: {len(mesh_objects())} meshes, {tris0} tris")
    export_fbx_per_part()
    save_decimated_lods()
    export_collision()
    print("EXPORT DONE")


if __name__ == "__main__":
    main()
