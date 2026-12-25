// ColdWarDataRows.h — one USTRUCT per CSV table in Content/Data/.
// (New for M1 — NOT yet compiled or run on UE 5.9.
//  Column names mirror the CSV headers exactly (DataTables import by property name), so
//  Tools/EditorPython/GenerateProject.py can fill a DataTable from each CSV via
//  UDataTableFunctionLibrary::FillDataTableFromCSVFile. Fields stay FString where the CSV
//  carries ranges or mixed units ('21-22' kn, '76m', '—') — parse in gameplay code, never
//  silently pick the flattering number (see Content/Data/README.md). Rows carry Source/Notes
//  so provenance travels with the data.)
#pragma once

#include "CoreMinimal.h"
#include "ColdWarDataRows.generated.h"

// DT_Submarines.csv — one boat class.
USTRUCT(BlueprintType)
struct FSubmarineRow
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ClassName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Nation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 YearInService = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString LengthFt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString BeamFt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 DisplacementSurfacedT = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 DisplacementSubmergedT = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString SpeedSurfacedKn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString SpeedSubmergedKn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 TestDepthFt = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 Crew = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString TorpedoTubes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 TorpedoLoad = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString DeckGun;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Notes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Source;
};

// DT_Torpedoes.csv — one torpedo type.
USTRUCT(BlueprintType)
struct FTorpedoRow
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Nation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 YearInService = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 DiameterIn = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString SpeedKn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString RangeYd;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 WarheadLb = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Guidance;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Notes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Source;
};

// DT_NavalBases.csv — one port or pen.
USTRUCT(BlueprintType)
struct FNavalBaseRow
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Nation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") double Latitude = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") double Longitude = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Faction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 YearAvailable = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Facilities;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Notes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Source;
};

// DT_Aircraft.csv — one maritime patrol / strike aircraft.
USTRUCT(BlueprintType)
struct FAircraftRow
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Nation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 YearInService = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Role;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 MaxSpeedKn = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 EnduranceH = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Sensors;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Weapons;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Notes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Source;
};

// DT_SurfaceShips.csv — one surface combatant or merchant.
USTRUCT(BlueprintType)
struct FSurfaceShipRow
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ClassName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Nation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 YearInService = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Type;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 DisplacementT = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 MaxSpeedKn = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Sonar;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ASWWeapons;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Notes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Source;
};

// DT_CoastalBatteries.csv — one coastal gun or missile battery.
// CalibreMm is FString because the Sopka row carries an em dash (missile, no gun calibre).
USTRUCT(BlueprintType)
struct FCoastalBatteryRow
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Nation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") double Latitude = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") double Longitude = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 YearInService = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString CalibreMm;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") double MaxRangeKm = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Type;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Notes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Source;
};

// DT_CampaignMissions.csv — one patrol assignment.
USTRUCT(BlueprintType)
struct FCampaignMissionRow
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString ID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Title;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Side;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") int32 Year = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Theatre;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Objective;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Notes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim") FString Source;
};
