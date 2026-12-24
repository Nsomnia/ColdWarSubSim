// UCampaignManager — Campaign manager: the war, the patrols, the port, the points.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Owns the campaign: side, date, war state, patrol assignments, port time, upgrade points, and the record of what the player has done. Patrols end on provisions, ammunition, mission completion or the player's choice; in port the player spends points, promotes crew, refits and takes new orders. Scripted flashpoints and the dynamic campaign both run through here.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CampaignManager.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UCampaignManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UCampaignManager();

	// 'USA' or 'USSR'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString Side;

	// Unspent upgrade points.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 UpgradePoints = 0;

	// Active patrol, or empty in port.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString CurrentPatrolId;

	// Begin a patrol from the current port.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void StartPatrol(FString MissionId);

	// Score the patrol and return to port.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void EndPatrol(bool bBoatSurvived);

	// Grant points (sinkings, mission success).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void AwardUpgradePoints(int32 Points, FString Reason);

};
