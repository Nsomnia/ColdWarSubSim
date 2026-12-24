# GenerateProject.py — headless Editor Python generator (stub).
#
# Run inside the Unreal Editor (headless), NOT as plain Python:
#   UnrealEditor-Cmd <path>/ColdWarSubSim.uproject \
#       -run=pythonscript -script=<path>/Tools/EditorPython/GenerateProject.py \
#       -unattended -nullrhi -AgentMode
#
# Purpose: the reproducible, editor-side half of the skeleton. Plain
# text files (docs, .h/.cpp, CSVs) are already in the repo; this script
# creates the things that can only exist inside the editor:
#   - Content folders (/Game/Maps, /Game/Blueprints, /Game/Data, /Game/Materials)
#   - DataTable assets from the CSVs in Content/Data/
#   - Stub Blueprints subclassing the C++ classes (see
#     Content/Blueprints/README.md for the mapping)
#   - A GrotonHarbour test map shell (M1)
#
# Status: STUB. The `unreal` module is only importable inside the
# editor; the functions below are sketched with TODOs and must be
# filled in on the desktop with UE 5.9 (note: in 5.9 the plugin is
# PythonScriptPlugin, and some older APIs such as
# MaterialEditingLibrary.create_material were removed — use
# AssetTools.create_asset instead).
#
# Verified 2026-12-23 on UE 5.9.0 Linux: the commandlet launches, loads the
# ColdWarSubSim module and invokes main() (it raises NotImplementedError here).
#
# TODO (M0 desktop verification): implement these functions, run with -nullrhi, record every
# error, and fix the API calls against the 5.9 `unreal` module before M1.

import unreal  # noqa: F401  (only exists inside the editor)


def create_content_folders():
    # TODO: unreal.EditorAssetLibrary.make_directory for
    # /Game/Maps, /Game/Blueprints, /Game/Data, /Game/Materials,
    # /Game/Geo, /Game/Audio.
    raise NotImplementedError("TODO (M0): create content folders")


def import_data_tables():
    # TODO: for each CSV in Content/Data/, use
    # unreal.AssetTools.create_asset with the matching row struct
    # (FSubmarineRow etc. — structs live in Source/.../Campaign and
    # Geo headers) and unreal.DataTableFactory.
    raise NotImplementedError("TODO (M0): import CSVs as DataTables")


def create_stub_blueprints():
    # TODO: AssetTools.create_asset for each Blueprint in
    # Content/Blueprints/README.md, parented to its C++ class.
    raise NotImplementedError("TODO (M1): create stub Blueprints")


def main():
    create_content_folders()
    import_data_tables()
    create_stub_blueprints()
    unreal.log("ColdWarSubSim GenerateProject: done.")


if __name__ == "__main__":
    main()
