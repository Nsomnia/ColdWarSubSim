# GenerateProject.py — headless Editor Python generator.
#
# Run inside the Unreal Editor (headless), NOT as plain Python:
#   UnrealEditor-Cmd <path>/ColdWarSubSim.uproject \
#       -run=pythonscript -script=<path>/Tools/EditorPython/GenerateProject.py \
#       -unattended -nullrhi -AgentMode
#
# Purpose: the reproducible, editor-side half of the project. Plain text
# files (docs, .h/.cpp, CSVs) are already in the repo; this script creates
# the things that can only exist inside the editor:
#   - Content folders (/Game/Maps, /Game/Blueprints, /Game/Data, /Game/Materials,
#     /Game/Geo, /Game/Audio)
#   - DataTable assets from the CSVs in Content/Data/ using the row structs in
#     Source/ColdWarSubSim/Campaign/ColdWarDataRows.h (column names match headers)
#   - Stub Blueprints subclassing the C++ classes (see Content/Blueprints/README.md)
#   - Empty map shells: /Game/Maps/MainMenu, /Game/Maps/Transition, /Game/Maps/GrotonHarbour
#
# Idempotent: existing assets are reused/skipped, never overwritten except the
# DataTable rows, which are re-imported from the CSV (CSV is the source of truth).
#
# Verification status: WRITTEN FOR UE 5.9, NOT YET RUN. Run it once on the
# Linux host and read the log: every step logs ok / skip / error and never
# aborts the whole run. Map creation needs LevelEditorSubsystem and may not
# work in a -nullrhi commandlet; if it fails, create the three empty maps in
# the editor (File > New Level > Empty Level, save under /Game/Maps with the
# same names) — everything else still succeeds.

import os

import unreal


DATA_DIR_NAME = "Data"

CONTENT_FOLDERS = [
    "/Game/Maps",
    "/Game/Blueprints",
    "/Game/Data",
    "/Game/Materials",
    "/Game/Geo",
    "/Game/Audio",
]

# (DataTable asset name, row struct name in ColdWarDataRows.h, CSV file name)
DATA_TABLES = [
    ("DT_Submarines", "SubmarineRow", "DT_Submarines.csv"),
    ("DT_Torpedoes", "TorpedoRow", "DT_Torpedoes.csv"),
    ("DT_NavalBases", "NavalBaseRow", "DT_NavalBases.csv"),
    ("DT_Aircraft", "AircraftRow", "DT_Aircraft.csv"),
    ("DT_SurfaceShips", "SurfaceShipRow", "DT_SurfaceShips.csv"),
    ("DT_CoastalBatteries", "CoastalBatteryRow", "DT_CoastalBatteries.csv"),
    ("DT_CampaignMissions", "CampaignMissionRow", "DT_CampaignMissions.csv"),
]

# (Blueprint asset name, C++ parent class name) — mirrors Content/Blueprints/README.md
BLUEPRINTS = [
    ("BP_Nautilus", "NautilusPawn"),
    ("BP_SubmarineBase", "SubmarinePawn"),
    ("BP_PlayerController", "ColdWarPlayerController"),
    ("BP_GameMode", "ColdWarGameMode"),
    ("BP_HUD", "ColdWarHUD"),
    ("BP_MainMenuGameMode", "MainMenuGameMode"),
    ("BP_MainMenuHUD", "MainMenuHUD"),
    ("BP_HelmStation", "HelmStation"),
    ("BP_DiveStation", "DiveStation"),
    ("BP_SonarStation", "SonarStation"),
    ("BP_RadarStation", "RadarStation"),
    ("BP_PeriscopeStation", "PeriscopeStation"),
    ("BP_FireControlStation", "FireControlStation"),
    ("BP_WeaponsStation", "WeaponsStation"),
    ("BP_ReactorStation", "ReactorStation"),
    ("BP_NavigationStation", "NavigationStation"),
    ("BP_RadioStation", "RadioStation"),
    ("BP_Torpedo_Mk14", "TorpedoActor"),
    ("BP_Torpedo_Mk16", "TorpedoActor"),
    ("BP_Torpedo_Mk37", "TorpedoActor"),
    ("BP_CoastalBattery", "CoastalBatteryActor"),
]

MAP_NAMES = ["MainMenu", "Transition", "GrotonHarbour"]


def _asset_tools():
    return unreal.AssetToolsHelpers.get_asset_tools()


def _row_struct(struct_name):
    """Resolve the UScriptStruct for a USTRUCT declared in the ColdWarSubSim module."""
    if hasattr(unreal, struct_name):
        cls = getattr(unreal, struct_name)
        if hasattr(cls, "static_struct"):
            return cls.static_struct()
        return cls
    obj = unreal.load_object(None, "/Script/ColdWarSubSim.%s" % struct_name)
    if obj is None:
        raise RuntimeError(
            "row struct %s not found — rebuild ColdWarSubSimEditor so ColdWarDataRows.h is reflected"
            % struct_name
        )
    return obj


def create_content_folders():
    for folder in CONTENT_FOLDERS:
        try:
            if unreal.EditorAssetLibrary.does_directory_exist(folder):
                unreal.log("GenerateProject: folder exists %s" % folder)
                continue
            if unreal.EditorAssetLibrary.make_directory(folder):
                unreal.log("GenerateProject: created folder %s" % folder)
            else:
                unreal.log_warning("GenerateProject: make_directory returned False for %s" % folder)
        except Exception as exc:  # noqa: BLE001 — keep going; per-item error goes to the log
            unreal.log_error("GenerateProject: folder %s failed: %s" % (folder, exc))


def import_data_tables():
    tools = _asset_tools()
    data_dir = os.path.join(unreal.Paths.project_content_dir(), DATA_DIR_NAME)
    for table_name, struct_name, csv_name in DATA_TABLES:
        try:
            csv_path = os.path.join(data_dir, csv_name)
            if not os.path.isfile(csv_path):
                unreal.log_warning("GenerateProject: missing CSV %s" % csv_path)
                continue
            asset_path = "/Game/Data/%s" % table_name
            if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
                table = unreal.EditorAssetLibrary.load_asset(asset_path)
            else:
                factory = unreal.DataTableFactory()
                factory.set_editor_property("struct", _row_struct(struct_name))
                table = tools.create_asset(table_name, "/Game/Data", unreal.DataTable, factory)
            if table is None:
                raise RuntimeError("AssetTools.create_asset returned None")
            if not unreal.DataTableFunctionLibrary.fill_data_table_from_csv_file(table, csv_path):
                raise RuntimeError(
                    "FillDataTableFromCSVFile returned False — check column names against %s" % struct_name
                )
            unreal.EditorAssetLibrary.save_loaded_asset(table)
            unreal.log("GenerateProject: imported %s from %s" % (asset_path, csv_path))
        except Exception as exc:  # noqa: BLE001
            unreal.log_error("GenerateProject: DataTable %s failed: %s" % (table_name, exc))


def create_stub_blueprints():
    tools = _asset_tools()
    for bp_name, class_name in BLUEPRINTS:
        try:
            asset_path = "/Game/Blueprints/%s" % bp_name
            if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
                unreal.log("GenerateProject: blueprint exists %s" % asset_path)
                continue
            parent = unreal.load_class(None, "/Script/ColdWarSubSim.%s" % class_name)
            if parent is None:
                raise RuntimeError("parent class /Script/ColdWarSubSim.%s not found" % class_name)
            factory = unreal.BlueprintFactory()
            factory.set_editor_property("parent_class", parent)
            bp = tools.create_asset(bp_name, "/Game/Blueprints", unreal.Blueprint, factory)
            if bp is None:
                raise RuntimeError("AssetTools.create_asset returned None")
            unreal.EditorAssetLibrary.save_loaded_asset(bp)
            unreal.log("GenerateProject: created blueprint %s (%s)" % (asset_path, class_name))
        except Exception as exc:  # noqa: BLE001
            unreal.log_error("GenerateProject: blueprint %s failed: %s" % (bp_name, exc))


def create_maps():
    try:
        level_editor = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    except Exception as exc:  # noqa: BLE001
        unreal.log_warning("GenerateProject: LevelEditorSubsystem unavailable: %s" % exc)
        level_editor = None

    if level_editor is None:
        unreal.log_warning(
            "GenerateProject: cannot create maps headless — create empty levels /Game/Maps/MainMenu, "
            "/Game/Maps/Transition and /Game/Maps/GrotonHarbour in the editor"
        )
        return

    for map_name in MAP_NAMES:
        asset_path = "/Game/Maps/%s" % map_name
        try:
            if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
                unreal.log("GenerateProject: map exists %s" % asset_path)
                continue
            if not level_editor.new_level(asset_path):
                raise RuntimeError("LevelEditorSubsystem.new_level returned False")
            level_editor.save_current_level()
            unreal.log("GenerateProject: created map %s" % asset_path)
        except Exception as exc:  # noqa: BLE001
            unreal.log_error("GenerateProject: map %s failed: %s" % (asset_path, exc))


def main():
    unreal.log("ColdWarSubSim GenerateProject: start.")
    create_content_folders()
    import_data_tables()
    create_stub_blueprints()
    create_maps()
    unreal.log("ColdWarSubSim GenerateProject: done (check log for errors above).")


if __name__ == "__main__":
    main()
