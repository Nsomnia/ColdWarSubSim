// FMissionData — Mission data row: one patrol assignment (struct, data-driven).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  A mission is data: ID, title, side, date window, theatre, objective and completion rules. Missions are loaded from DT_CampaignMissions.csv. The struct holds one row; CampaignManager owns the list.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "MissionData.generated.h"

USTRUCT(BlueprintType)
struct FMissionData
{
	GENERATED_BODY()

	// Stable ID (e.g. 'M003').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString MissionId;

	// Display title.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Title;

	// 'USA' or 'USSR'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Side;

	// Earliest year the mission is available.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 Year = 0;

	// Theatre ID.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Theatre;

	// Objective text shown to the player.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Objective;

};
