# GenerateProject.py — headless Editor Python generator for ColdWarSubSim (M0-03).
#
# Run inside the Unreal Editor, NOT as plain Python:
#   UnrealEditor-Cmd <path>/ColdWarSubSim.uproject \
#       -run=pythonscript -script=<path>/Tools/EditorPython/GenerateProject.py \
#       -unattended -nullrhi -AgentMode
#
# Reproducible, editor-side half of the project skeleton. Plain-text files
# (docs, .h/.cpp, CSVs) already live in the repo; this script creates the
# things that can only exist inside the editor:
#   1. Content folders (/Game/Data, /Game/Blueprints/..., /Game/Maps, ...)
#   2. DataTables in /Game/Data from Content/Data/DT_*.csv, using the
#      FTableRowBase row structs in Source/ColdWarSubSim/Core/DataTableRows.h
#   3. Stub Blueprints subclassing the C++ classes (naming map below)
#   4. Empty map shells for the M1 theatre: /Game/Maps/MainMenu (title screen),
#      /Game/Maps/OpenOcean and /Game/Maps/GrotonHarbour (shell only; the real
#      harbour is built in M1-01). Transition exists and is left alone.
#   5. Writes Saved/GenerateProjectResult.json with a machine-readable report
#      (exit code alone is not proof — the report names every asset created
#      or skipped).
#
# Verified 2026-12-24 on UE 5.9.0 Linux, headless (nullrhi): see TODO.md M0-03.
# Additions merged from m1/title-screen (BP_MainMenuGameMode, BP_MainMenuHUD and
# the MainMenu/GrotonHarbour map shells) have NOT been run yet.

import csv
import json
import os
import unreal

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
PROJECT = os.path.join(ROOT, "ColdWarSubSim")
CSV_DIR = os.path.join(PROJECT, "Content", "Data")
REPORT_PATH = os.path.join(PROJECT, "Saved", "GenerateProjectResult.json")

# CSV stem -> (FTableRowBase struct name, row-name column)
DATA_TABLES = {
    "DT_Aircraft": ("FDAircraftRow", "ID"),
    "DT_CampaignMissions": ("FDCampaignMissionRow", "ID"),
    "DT_CoastalBatteries": ("FDCoastalBatteryRow", "ID"),
    "DT_NavalBases": ("FDNavalBaseRow", "ID"),
    "DT_Submarines": ("FDSubmarineRow", "ID"),
    "DT_SurfaceShips": ("FDSurfaceShipRow", "ID"),
    "DT_Torpedoes": ("FDTorpedoRow", "ID"),
}

CONTENT_FOLDERS = [
    "/Game/Data",
    "/Game/Blueprints",
    "/Game/Blueprints/Submarine",
    "/Game/Blueprints/Stations",
    "/Game/Blueprints/Weapons",
    "/Game/Blueprints/UI",
    "/Game/Blueprints/AI",
    "/Game/Maps",
]

# Blueprint asset name -> C++ parent class name (Content/Blueprints/README.md).
STUB_BLUEPRINTS = [
    ("/Game/Blueprints/Submarine/BP_Nautilus", "NautilusPawn"),
    ("/Game/Blueprints/Submarine/BP_SubmarineBase", "SubmarinePawn"),
    ("/Game/Blueprints/BP_PlayerController", "ColdWarPlayerController"),
    ("/Game/Blueprints/BP_GameMode", "ColdWarGameMode"),
    ("/Game/Blueprints/UI/BP_HUD", "ColdWarHUD"),
    ("/Game/Blueprints/UI/BP_MainMenuHUD", "MainMenuHUD"),
    ("/Game/Blueprints/BP_MainMenuGameMode", "MainMenuGameMode"),
    ("/Game/Blueprints/Stations/BP_HelmStation", "HelmStation"),
    ("/Game/Blueprints/Stations/BP_DiveStation", "DiveStation"),
    ("/Game/Blueprints/Stations/BP_SonarStation", "SonarStation"),
    ("/Game/Blueprints/Stations/BP_RadarStation", "RadarStation"),
    ("/Game/Blueprints/Stations/BP_PeriscopeStation", "PeriscopeStation"),
    ("/Game/Blueprints/Stations/BP_FireControlStation", "FireControlStation"),
    ("/Game/Blueprints/Stations/BP_WeaponsStation", "WeaponsStation"),
    ("/Game/Blueprints/Stations/BP_ReactorStation", "ReactorStation"),
    ("/Game/Blueprints/Stations/BP_NavigationStation", "NavigationStation"),
    ("/Game/Blueprints/Stations/BP_RadioStation", "RadioStation"),
    ("/Game/Blueprints/Weapons/BP_Torpedo_Mk14", "TorpedoActor"),
    ("/Game/Blueprints/Weapons/BP_Torpedo_Mk16", "TorpedoActor"),
    ("/Game/Blueprints/Weapons/BP_Torpedo_Mk37", "TorpedoActor"),
    ("/Game/Blueprints/AI/BP_CoastalBattery", "CoastalBatteryActor"),
    ("/Game/Blueprints/AI/BP_SubmarineAIController", "SubmarineAIController"),
    ("/Game/Blueprints/AI/BP_SurfaceShipAIController", "SurfaceShipAIController"),
    ("/Game/Blueprints/AI/BP_AircraftAIController", "AircraftAIController"),
]

# Empty map shells the project refers to. GrotonHarbour stays M1-01 territory
# (it needs GEO-02 terrain); only create a shell if it does not exist yet.
MAP_SHELLS = [
    "/Game/Maps/MainMenu",
    "/Game/Maps/OpenOcean",
    "/Game/Maps/GrotonHarbour",
]


def log(msg):
    unreal.log("[GenerateProject] " + msg)


def create_content_folders(report):
    for folder in CONTENT_FOLDERS:
        existed = unreal.EditorAssetLibrary.does_directory_exist(folder)
        if not existed:
            unreal.EditorAssetLibrary.make_directory(folder)
        report["folders"].append({"path": folder, "created": not existed})


def _read_csv_rows(path):
    with open(path, "r", encoding="utf-8", newline="") as fh:
        rows = list(csv.reader(fh))
    if not rows:
        return [], []
    header = rows[0]
    body = [r for r in rows[1:] if len(r) >= len(header) and any(c.strip() for c in r)]
    return header, body


def import_data_tables(report):
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    for stem, (struct_name, key_col) in DATA_TABLES.items():
        csv_path = os.path.join(CSV_DIR, stem + ".csv")
        entry = {"csv": os.path.relpath(csv_path, ROOT), "struct": struct_name, "rows": 0, "problems": []}
        report["data_tables"].append(entry)
        if not os.path.exists(csv_path):
            entry["problems"].append("CSV missing")
            continue
        header, body = _read_csv_rows(csv_path)
        if key_col not in header:
            entry["problems"].append("key column %s missing from CSV header" % key_col)
            continue
        # Python exposes UE struct names without the leading F (FDAircraftRow
        # -> DAircraftRow); /Script/ColdWarSubSim.DAircraftRow is the UObject path.
        py_struct_name = struct_name[1:] if struct_name.startswith("F") else struct_name
        struct = unreal.load_object(None, "/Script/ColdWarSubSim." + py_struct_name)
        if struct is None:
            entry["problems"].append("row struct not found: " + py_struct_name)
            continue

        asset_path = "/Game/Data/" + stem
        # Re-running is safe: an existing table is loaded and re-filled from
        # the CSV (edit the CSV, re-run, never hand-edit the uasset); a missing
        # table is created with the matching row struct.
        table = None
        if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
            table = unreal.EditorAssetLibrary.load_asset(asset_path)
            entry["reused"] = True
        if table is None:
            factory = unreal.DataTableFactory()
            factory.struct = struct
            table = asset_tools.create_asset(stem, "/Game/Data", unreal.DataTable, factory)
            if table is None:
                entry["problems"].append("create_asset returned None")
                continue
        if table.get_editor_property("row_struct") != struct:
            entry["problems"].append("row struct mismatch on existing table")
            continue

        # DataTable expects the first column to be the row name; the CSVs put
        # ID first, so feed the CSV text straight to the table's CSV importer.
        with open(csv_path, "r", encoding="utf-8", newline="") as fh:
            csv_text = fh.read()
        ok = unreal.DataTableFunctionLibrary.fill_data_table_from_csv_string(table, csv_text)
        if not ok:
            entry["problems"].append("fill_data_table_from_csv_string returned false")
        entry["rows"] = len(body)
        unreal.EditorAssetLibrary.save_loaded_asset(table, only_if_is_dirty=False)
        entry["asset"] = asset_path


def create_stub_blueprints(report):
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    for asset_path, parent_name in STUB_BLUEPRINTS:
        entry = {"path": asset_path, "parent": parent_name}
        report["blueprints"].append(entry)
        parent = unreal.load_object(None, "/Script/ColdWarSubSim." + parent_name)
        if parent is None:
            entry["error"] = "C++ class not found: " + parent_name
            continue
        folder, name = asset_path.rsplit("/", 1)
        if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
            entry["existed"] = True
            continue
        factory = unreal.BlueprintFactory()
        factory.set_editor_property("parent_class", parent)
        bp = asset_tools.create_asset(name, folder, unreal.Blueprint, factory)
        if bp is None:
            entry["error"] = "create_asset returned None"
            continue
        unreal.EditorAssetLibrary.save_loaded_asset(bp, only_if_is_dirty=False)
        entry["existed"] = False


def create_map_shells(report):
    les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    for map_path in MAP_SHELLS:
        entry = {"path": map_path}
        report["maps"].append(entry)
        if unreal.EditorAssetLibrary.does_asset_exist(map_path):
            entry["existed"] = True
            continue
        ok = les.new_level(map_path)
        entry["created"] = bool(ok)
        if ok:
            les.save_current_level()


def main():
    report = {"folders": [], "data_tables": [], "blueprints": [], "maps": [], "problems": []}
    create_content_folders(report)
    import_data_tables(report)
    create_stub_blueprints(report)
    create_map_shells(report)
    for t in report["data_tables"]:
        for prob in t.get("problems", []):
            report["problems"].append("datatable %s: %s" % (t["csv"], prob))
    for bp in report["blueprints"]:
        if "error" in bp:
            report["problems"].append("blueprint %s: %s" % (bp["path"], bp["error"]))
    with open(REPORT_PATH, "w", encoding="utf-8") as fh:
        json.dump(report, fh, indent=2)
    log("done; report written to " + REPORT_PATH)
    if report["problems"]:
        for prob in report["problems"]:
            unreal.log_error("[GenerateProject] " + prob)
    log("folders=%d data_tables=%d blueprints=%d maps=%d" % (
        len(report["folders"]), len(report["data_tables"]),
        len(report["blueprints"]), len(report["maps"])))


if __name__ == "__main__":
    main()
