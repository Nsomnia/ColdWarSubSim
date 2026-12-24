// UCrewSystem — Crew: roster, skills, morale, fatigue, officers and departments.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The human system. The roster (officers and enlisted, with department, skills, morale, fatigue and rank) lives here; stations ask it how well their officer performs, and the campaign asks it who deserves a promotion or a medal. Morale decays on long patrols and recovers in port and with good food; tired crews break things. Crew data itself is in FCrewMember (Campaign/CrewMember.h).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CrewSystem.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UCrewSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UCrewSystem();

	// Officers aboard (12 in the 2015 design).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 OfficerCount = 0;

	// Enlisted aboard (50-100 in the 2015 design).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 EnlistedCount = 0;

	// Fleet-wide morale 0-100.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float AverageMorale = 0.0f;

	// Effective skill of a department (0-1).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetDepartmentSkill(FString Department);

	// Advance fatigue for time passed.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ApplyFatigue(float Hours);

	// Promote a crew member (campaign action).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void PromoteCrewMember(FString CrewId);

};
