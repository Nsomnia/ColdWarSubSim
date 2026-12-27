#!/usr/bin/env bash
# Tools/launch_ue.sh -- launch Unreal Engine 5 with the ColdWarSubSim project.
#
# Linux host workflow (the engine is expected at /opt/unreal-engine, or point
# UE_ROOT at your install; both the engine root and its Engine/ dir work).
#
#   ./Tools/launch_ue.sh              open the UE5 GUI editor with the project
#   ./Tools/launch_ue.sh --mcp        also start the built-in Unreal MCP server
#                                     on http://127.0.0.1:8000/mcp (loopback)
#   ./Tools/launch_ue.sh --headless   no window (nullrhi, offscreen, AgentMode)
#   ./Tools/launch_ue.sh --dry-run    print what would run, launch nothing
#   ./Tools/launch_ue.sh --help       this help
#
# Any other arguments are passed through to UnrealEditor, e.g.
#   ./Tools/launch_ue.sh -log -ExecCmds="stat fps"
#   ./Tools/launch_ue.sh -- --port=8001
#
# Notes for people coming from UE4 / Windows:
# - There is no Epic Games Launcher build dialog on Linux: the engine is a
#   compiled checkout/install directory containing Engine/Binaries/Linux/UnrealEditor.
#   If it is somewhere else, run:  UE_ROOT=~/UnrealEngine ./Tools/launch_ue.sh
# - Unreal refuses to run as root; use your normal desktop user.
# - Launching the GUI rewrites ColdWarSubSim/Config/DefaultInput.ini with
#   engine defaults (known pitfall, see TODO.md).  After you quit the editor,
#   revert that churn with:
#       git checkout -- ColdWarSubSim/Config/DefaultInput.ini
# - First GUI open will warn about missing maps (/Game/Maps/GrotonHarbour)
#   until M1 creates them; that is expected (see Docs/13-Setup-Guide.md).
set -euo pipefail

PROJECT_NAME="ColdWarSubSim"
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROJECT_DIR="$ROOT/$PROJECT_NAME"
PROJECT="$PROJECT_DIR/$PROJECT_NAME.uproject"

usage() { sed -n '2,32p' "$0" | sed 's/^# \{0,1\}//'; }

MODE_GUI=1
START_MCP=0
DRY_RUN=0
EXTRA_ARGS=()
while [ $# -gt 0 ]; do
  case "$1" in
    -h|--help) usage; exit 0 ;;
    --dry-run) DRY_RUN=1 ;;
    --mcp) START_MCP=1 ;;
    --headless) MODE_GUI=0 ;;
    --) shift; EXTRA_ARGS+=("$@"); break ;;
    *) EXTRA_ARGS+=("$1") ;;
  esac
  shift
done

# --- platform / user checks -------------------------------------------------
if [ "$(uname -s)" != "Linux" ]; then
  echo "launch_ue.sh: this helper targets Linux (found $(uname -s))." >&2
  echo "  On Windows use the Epic Launcher / .uproject double-click." >&2
  exit 1
fi
if [ "$(id -u)" -eq 0 ]; then
  echo "launch_ue.sh: Unreal Engine refuses to run as root -- run as your normal user." >&2
  exit 1
fi
if [ ! -f "$PROJECT" ]; then
  echo "launch_ue.sh: project file not found: $PROJECT" >&2
  exit 1
fi

# --- locate the engine ------------------------------------------------------
normalize_engine() {
  local p="${1%/}"
  if [ -x "$p/Engine/Binaries/Linux/UnrealEditor" ]; then
    printf '%s\n' "$p"
  elif [ -x "$p/Binaries/Linux/UnrealEditor" ]; then
    (cd "$p/.." && pwd)
  else
    return 1
  fi
}

ENGINE=""
if [ -n "${UE_ROOT:-}" ]; then
  if ! ENGINE="$(normalize_engine "$UE_ROOT")"; then
    echo "launch_ue.sh: UE_ROOT=$UE_ROOT has no Engine/Binaries/Linux/UnrealEditor" >&2
    exit 1
  fi
else
  for cand in \
    "/opt/unreal-engine" \
    "$HOME/UnrealEngine" \
    "$HOME/UnrealEngine/Engine" \
    "$HOME/UnrealEngine-5.9" \
    "/usr/local/UnrealEngine" \
    "/usr/local/unreal-engine"; do
    if ENGINE="$(normalize_engine "$cand" 2>/dev/null)"; then break; fi
    ENGINE=""
  done
fi
if [ -z "$ENGINE" ]; then
  cat >&2 <<EOF
launch_ue.sh: Unreal Engine 5 not found.

Looked for Engine/Binaries/Linux/UnrealEditor in:
  /opt/unreal-engine, \$HOME/UnrealEngine, \$HOME/UnrealEngine-5.9,
  /usr/local/UnrealEngine, /usr/local/unreal-engine

On Linux the engine is a compiled install (no Epic Launcher project dialog).
Install/build UE 5.9 (see Docs/13-Setup-Guide.md), then either symlink it to
/opt/unreal-engine or run:
  UE_ROOT=/path/to/UnrealEngine ./Tools/launch_ue.sh
EOF
  exit 1
fi
EDITOR="$ENGINE/Engine/Binaries/Linux/UnrealEditor"
if [ ! -x "$EDITOR" ]; then
  echo "launch_ue.sh: editor binary not executable: $EDITOR" >&2
  exit 1
fi

# --- version / association sanity check ------------------------------------
engine_ver="unknown"
bv="$ENGINE/Engine/Build/Build.version"
if [ -f "$bv" ]; then
  maj=$(sed -n 's/.*"MajorVersion"[[:space:]]*:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$bv" | head -1)
  min=$(sed -n 's/.*"MinorVersion"[[:space:]]*:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$bv" | head -1)
  pat=$(sed -n 's/.*"PatchVersion"[[:space:]]*:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$bv" | head -1)
  cl=$(sed -n 's/.*"Changelist"[[:space:]]*:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$bv" | head -1)
  if [ -n "$maj" ] && [ -n "$min" ]; then
    engine_ver="${maj}.${min}.${pat:-0} (CL ${cl:-?})"
    assoc=$(sed -n 's/.*"EngineAssociation"[[:space:]]*:[[:space:]]*"\([^"]*\)".*/\1/p' "$PROJECT" | head -1)
    if [ -n "$assoc" ] && [ "$assoc" = "${maj}.${min}" ]; then
      : # match
    elif [ -n "$assoc" ] && [ "$assoc" != "${maj}.${min}" ]; then
      echo "warning: project EngineAssociation is \"$assoc\" but this engine is ${maj}.${min}; UE may ask to convert/retarget." >&2
    fi
  fi
fi

# --- display check for GUI mode --------------------------------------------
if [ "$MODE_GUI" -eq 1 ] && [ "$DRY_RUN" -eq 0 ]; then
  if [ -z "${DISPLAY:-}" ] && [ -z "${WAYLAND_DISPLAY:-}" ]; then
    echo "launch_ue.sh: no GUI display detected (DISPLAY/WAYLAND_DISPLAY unset)." >&2
    echo "  For a windowless run use:  ./Tools/launch_ue.sh --headless" >&2
    exit 1
  fi
fi

# --- assemble arguments -----------------------------------------------------
ARGS=("$PROJECT")
if [ "$MODE_GUI" -eq 0 ]; then
  ARGS+=(-nullrhi -RenderOffScreen -unattended -AgentMode)
fi
if [ "$START_MCP" -eq 1 ]; then
  ARGS+=(-ModelContextProtocolStartServer -ModelContextProtocolPort=8000)
fi
# pass-through args come last so they can override defaults
if [ "${#EXTRA_ARGS[@]}" -gt 0 ]; then
  ARGS+=("${EXTRA_ARGS[@]}")
fi

echo "Engine : $EDITOR"
echo "Version: $engine_ver"
echo "Project: $PROJECT"
if [ "$MODE_GUI" -eq 1 ]; then
  echo "Mode   : GUI editor"
else
  echo "Mode   : headless (nullrhi / offscreen / AgentMode)"
fi
if [ "$START_MCP" -eq 1 ]; then
  echo "MCP    : http://127.0.0.1:8000/mcp (loopback only)"
fi
printf 'Command:'
printf ' %q' "$EDITOR" "${ARGS[@]}"
printf '\n'

if [ "$DRY_RUN" -eq 1 ]; then
  echo "(dry run -- not launching)"
  exit 0
fi

if [ "$MODE_GUI" -eq 1 ]; then
  cat <<EOF
Reminder: this GUI launch rewrites Config/DefaultInput.ini with engine
defaults (known pitfall). After the editor exits, clean up with:
  git checkout -- ColdWarSubSim/Config/DefaultInput.ini
EOF
fi

cd "$PROJECT_DIR"
exec "$EDITOR" "${ARGS[@]}"
