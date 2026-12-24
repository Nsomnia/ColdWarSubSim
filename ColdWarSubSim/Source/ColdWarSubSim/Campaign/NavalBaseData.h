// FNavalBaseData — Naval base data row: one port/pen (struct, data-driven).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  One base: name, nation, lat/long, faction, year available, facilities. Bases are loaded from DT_NavalBases.csv; CoastlineManager uses them to find the theatre level for a position, and CampaignManager uses them for port time. Year available enforces the anachronism rules (Holy Loch 1961+, Kings Bay never in window).
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NavalBaseData.generated.h"

USTRUCT(BlueprintType)
struct FNavalBaseData
{
	GENERATED_BODY()

	// Stable ID (e.g. 'GROTON').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString BaseId;

	// Display name.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Name;

	// Nation.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Nation;

	// Latitude in degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double Latitude = 0.0;

	// Longitude in degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double Longitude = 0.0;

	// First year the base exists for the player.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 YearAvailable = 0;

};
