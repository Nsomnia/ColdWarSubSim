"""
gen_textures.py -- reproducible texture generator for the Nautilus exterior.

Usage (headless):
    blender -b --python gen_textures.py [-- <texture_out_dir>]

Builds the hull-number decal texture `T_Nautilus_HullNumber_571.png`:
  1. renders the numeral "571" (DejaVu Sans Bold / Liberation Sans Bold) as a
     white-on-black orthographic mask over a 2:1 canvas (1024x512), then
  2. composites that mask with ImageMagick (`magick`, Lighten) onto the hull
     paint grey rgb(50,54,58) -> 3-channel sRGB PNG (PNG24, no alpha).

Why that colour?  The M_Nautilus_HullNumber material feeds the texture's
red/green/blue into a MixRGB factor: black (0) -> hull paint, white (1) ->
off-white numerals.  Background rgb(50,54,58) is the sRGB value of the hull
paint's linear (0.032, 0.037, 0.042), so the plate matches the sail paint.
Requires `magick` (ImageMagick 7) on PATH.
"""
import os
import shutil
import subprocess
import sys
import tempfile

import bpy

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
here = os.path.dirname(os.path.abspath(__file__))
out_dir = argv[0] if argv else os.path.join(os.path.dirname(here), "Textures")
os.makedirs(out_dir, exist_ok=True)
final_png = os.path.join(out_dir, "T_Nautilus_HullNumber_571.png")

FONT_CANDIDATES = [
    "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
    "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
    "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf",
]


def render_mask(mask_path):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    bpy.ops.object.text_add(location=(0, 0, 0))
    t = bpy.context.object
    t.data.body = "571"
    t.data.size = 1.0
    t.data.extrude = 0.0
    t.data.offset = 0.004
    for cand in FONT_CANDIDATES:
        if os.path.exists(cand):
            t.data.font = bpy.data.fonts.load(cand)
            break
    # stand the text up facing -Y so an orthographic camera on -Y sees it
    t.rotation_euler = (1.5707963267948966, 0.0, 0.0)
    bpy.context.view_layer.update()
    dg = bpy.context.evaluated_depsgraph_get()
    ev = t.evaluated_get(dg)
    me = ev.to_mesh()
    pts = [ev.matrix_world @ v.co for v in me.vertices]
    ev.to_mesh_clear()
    xs = [p.x for p in pts]
    zs = [p.z for p in pts]
    cx = (min(xs) + max(xs)) * 0.5
    cz = (min(zs) + max(zs)) * 0.5
    w = max(xs) - min(xs)
    h = max(zs) - min(zs)

    cam_data = bpy.data.cameras.new("Cam")
    cam_data.type = "ORTHO"
    cam = bpy.data.objects.new("Cam", cam_data)
    scene.collection.objects.link(cam)
    cam.location = (cx, -5.0, cz)
    cam.rotation_euler = (1.5707963267948966, 0.0, 0.0)
    scene.camera = cam
    # 2:1 canvas, numerals span ~72% of the width, centred.
    cam_data.ortho_scale = w / 0.72
    cam_data.sensor_fit = "HORIZONTAL"
    scene.render.resolution_x = 1024
    scene.render.resolution_y = 512
    scene.render.resolution_percentage = 100

    mat = bpy.data.materials.new("White")
    mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    emit = nt.nodes.new("ShaderNodeEmission")
    emit.inputs[0].default_value = (4.0, 4.0, 4.0, 1.0)
    emit.inputs[1].default_value = 1.0
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    nt.links.new(emit.outputs[0], out.inputs[0])
    t.data.materials.append(mat)

    scene.render.engine = "BLENDER_EEVEE"
    scene.render.film_transparent = False
    scene.render.image_settings.file_format = "PNG"
    scene.render.image_settings.color_mode = "RGBA"
    scene.world = bpy.data.worlds.new("W")
    scene.world.use_nodes = True
    scene.world.node_tree.nodes["Background"].inputs[1].default_value = 0.0
    scene.view_settings.view_transform = "Standard"
    scene.render.filepath = mask_path
    bpy.ops.render.render(write_still=True)
    print(f"mask: digits {w:.3f} x {h:.3f}, height fraction of canvas "
          f"{h / (cam_data.ortho_scale * 0.5):.3f}")


def main():
    if shutil.which("magick") is None:
        raise SystemExit("ImageMagick 7 (`magick`) not found on PATH")
    with tempfile.TemporaryDirectory(prefix="nautilus_tex_") as tmp:
        mask = os.path.join(tmp, "_fontmask.png")
        render_mask(mask)
        # Lighten(mask, hull paint grey) -> background = hull paint, digits = white
        subprocess.run(
            ["magick", mask,
             "(", "-size", "1024x512", "xc:rgb(50,54,58)", ")",
             "-compose", "Lighten", "-composite",
             "-alpha", "off", "-depth", "8",
             "-define", "png:color-type=2",
             final_png],
            check=True,
        )
    print("WROTE", final_png)


if __name__ == "__main__":
    main()
