#!/usr/bin/env bash
# Tools/nautilus.sh -- reproducible headless pipeline for the USS Nautilus (SSN-571)
# exterior source asset in SourceAssets/Boats/USS_Nautilus_SSN571/.
#
#   ./Tools/nautilus.sh textures   regenerate Textures/T_Nautilus_HullNumber_571.png
#   ./Tools/nautilus.sh build      build Export/Nautilus_Exterior_LOD0.blend
#   ./Tools/nautilus.sh renders    render the 8 proof shots + hero into Renders/
#   ./Tools/nautilus.sh export     per-part FBX, LOD1/LOD2 blends, collision OBJ
#   ./Tools/nautilus.sh all        textures -> build -> renders -> export
#   ./Tools/nautilus.sh check      verify deliverables exist and print counts
#
# Override the Blender binary with BLENDER=/path/to/blender.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ASSET="$ROOT/SourceAssets/Boats/USS_Nautilus_SSN571"
BLENDER="${BLENDER:-blender}"

textures() { "$BLENDER" -b --python "$ASSET/Blender/gen_textures.py"; }
build()    { "$BLENDER" -b --python "$ASSET/Blender/build_nautilus_exterior.py"; }
renders()  { "$BLENDER" -b --python "$ASSET/Blender/preview_nautilus.py" -- "$ASSET/Renders"; }
export()   { "$BLENDER" -b --python "$ASSET/Blender/export_lods.py"; }

check() {
  local fail=0
  req=(
    "Export/Nautilus_Exterior_LOD0.blend"
    "Export/LODs/Nautilus_Exterior_LOD1.blend"
    "Export/LODs/Nautilus_Exterior_LOD2.blend"
    "Export/Collision/Nautilus_Exterior_Collision.obj"
    "Textures/T_Nautilus_HullNumber_571.png"
    "Renders/Nautilus_Exterior_Hero.png"
  )
  for f in "${req[@]}"; do
    if [ -s "$ASSET/$f" ]; then
      printf 'ok    %s\n' "$f"
    else
      printf 'MISS  %s\n' "$f"; fail=1
    fi
  done
  nfbx=$(find "$ASSET/Export/FBX" -maxdepth 1 -name 'SM_Nautilus_*.fbx' | wc -l)
  nren=$(find "$ASSET/Renders" -maxdepth 1 -name '*.png' | wc -l)
  printf 'fbx parts: %s\nrender shots: %s\n' "$nfbx" "$nren"
  [ "$nfbx" -eq 26 ] || { echo "expected 26 FBX parts"; fail=1; }
  [ "$nren" -eq 9 ] || { echo "expected 9 renders"; fail=1; }
  "$BLENDER" --version | head -1
  exit "$fail"
}

case "${1:-all}" in
  textures) textures ;;
  build)    build ;;
  renders)  renders ;;
  export)   export ;;
  all)      textures; build; renders; export ;;
  check)    check ;;
  *) sed -n '2,12p' "$0"; exit 2 ;;
esac
