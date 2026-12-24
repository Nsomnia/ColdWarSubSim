// FCrewMember — Crew member data row: one officer or enlisted sailor (struct).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  One person: name, rank, department, skills, morale, fatigue, and the passive/active abilities the 2015 design gave the crew. Crew data is saved in ColdWarSaveGame; CrewSystem owns the roster at runtime.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "CrewMember.generated.h"

USTRUCT(BlueprintType)
struct FCrewMember
{
	GENERATED_BODY()

	// Stable ID.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString CrewId;

	// Name.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Name;

	// Rank (e.g. 'LT', 'CPO', 'SN').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Rank;

	// Sonar, Weapons, Engineering, Navigation, etc.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Department;

	// Department skill 0-1.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float Skill = 0.0f;

	// Morale 0-100.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float Morale = 0.0f;

	// Fatigue 0-100.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float Fatigue = 0.0f;

};
