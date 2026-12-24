"""
preview_nautilus.py -- EEVEE proof renders for the USS Nautilus exterior.

Usage (headless):
    blender -b --python preview_nautilus.py -- <outdir> [blend_path]

Renders the standard 8-shot proof set plus a hero beauty shot into <outdir>.
The blend defaults to ../Export/Nautilus_Exterior_LOD0.blend relative to this
script.  A dark water plane is placed at the design waterline (z = 0) for the
hero and three-quarter shots; detail shots hide it so the submerged hull,
rudder and screws can be inspected.
"""
import bpy
import math
import os
import sys
from mathutils import Vector

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
here = os.path.dirname(os.path.abspath(__file__))
outdir = argv[0] if len(argv) > 0 else os.path.join(os.path.dirname(here), "Renders")
blend = argv[1] if len(argv) > 1 else os.path.join(os.path.dirname(here), "Export", "Nautilus_Exterior_LOD0.blend")

bpy.ops.wm.open_mainfile(filepath=blend)
scene = bpy.context.scene
scene.render.engine = 'BLENDER_EEVEE'
scene.render.film_transparent = False
scene.view_settings.view_transform = 'AgX'
try:
    scene.view_settings.look = 'AgX - Medium High Contrast'
except Exception:
    pass

# --- world & lights (cool overcast ocean sky, warm key, blue fill, rim)
w = bpy.data.worlds.new('NautilusPreview')
scene.world = w
w.use_nodes = True
bg = w.node_tree.nodes['Background']
bg.inputs[0].default_value = (0.30, 0.39, 0.52, 1.0)
bg.inputs[1].default_value = 0.90

def add_sun(name, energy, color, rot_deg, angle_deg=2.5):
    d = bpy.data.lights.new(name, 'SUN')
    d.energy = energy
    d.color = color
    d.angle = math.radians(angle_deg)
    o = bpy.data.objects.new(name, d)
    scene.collection.objects.link(o)
    o.rotation_euler = tuple(math.radians(a) for a in rot_deg)
    return o

add_sun('Key', 4.2, (1.0, 0.97, 0.92), (48, 0, 35))
add_sun('Fill', 1.15, (0.65, 0.78, 1.0), (62, 0, -150))
add_sun('Rim', 1.6, (1.0, 0.9, 0.8), (25, 0, 200))

# --- water plane at the design waterline
bpy.ops.mesh.primitive_plane_add(size=4000.0, location=(0.0, 0.0, 0.0))
ocean = bpy.context.active_object
ocean.name = 'Preview_Ocean'
om = bpy.data.materials.new('M_Preview_Ocean')
om.use_nodes = True
ob = next(n for n in om.node_tree.nodes if n.type == 'BSDF_PRINCIPLED')
ob.inputs['Base Color'].default_value = (0.012, 0.030, 0.048, 1.0)
ob.inputs['Roughness'].default_value = 0.14
ob.inputs['Metallic'].default_value = 0.0
ob.inputs['IOR'].default_value = 1.33
ocean.data.materials.append(om)

cam_d = bpy.data.cameras.new('Cam')
cam = bpy.data.objects.new('Cam', cam_d)
scene.collection.objects.link(cam)
scene.camera = cam


def shot(name, loc, target, lens=50, res=(1400, 700), ortho=None, water=True, folder=None):
    ocean.hide_render = not water
    cam.location = Vector(loc)
    d = Vector(target) - Vector(loc)
    cam.rotation_euler = d.to_track_quat('-Z', 'Y').to_euler()
    if ortho:
        cam_d.type = 'ORTHO'
        cam_d.ortho_scale = ortho
    else:
        cam_d.type = 'PERSP'
        cam_d.lens = lens
    scene.render.resolution_x, scene.render.resolution_y = res
    out = folder or outdir
    os.makedirs(out, exist_ok=True)
    scene.render.filepath = os.path.join(out, name)
    bpy.ops.render.render(write_still=True)
    print('shot', name)


# hero beauty shot (goes to Renders/ root when outdir is the Renders folder)
shot('Nautilus_Exterior_Hero.png', (90, -72, 13), (-1, 0, 1.0), lens=40, res=(1600, 800), water=True)
shot('01_side.png', (0, -150, 1.6), (0, 0, 1.6), ortho=106, res=(1600, 580), water=False)
shot('02_three_quarter_bow.png', (90, -66, 16), (0, 0, 0.5), lens=40, res=(1400, 760), water=True)
shot('03_three_quarter_stern.png', (-86, -62, 17), (-6, 0, 0.2), lens=42, res=(1400, 760), water=True)
shot('04_hull_number.png', (26, -24, 10.5), (9.9, 0, 7.0), lens=60, res=(1200, 700), water=False)
shot('05_sail_masts_close.png', (23, -15, 12.2), (8.8, 0, 9.8), lens=52, res=(1200, 750), water=False)
shot('06_stern_props.png', (-62, -15, -1.0), (-45.2, 1.4, -2.2), lens=52, res=(1200, 700), water=False)
shot('07_top_plan.png', (0, -0.8, 140), (0, 0, 1.0), ortho=106, res=(1600, 440), water=False)
shot('08_bow_close.png', (66, -22, 3.5), (43, 0, -0.5), lens=55, res=(1200, 700), water=False)
