// UPatrolManager — Patrol manager: provisions, ammunition, patrol clock, return.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The patrol itself: provisions and ammunition burn, the patrol clock, and the decision to return. A patrol ends when provisions, ammunition or the mission dictate, or when the player chooses to return — and returning to port takes game time (transit at high compression).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PatrolManager.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UPatrolManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPatrolManager();

	// Food remaining, 0-100%.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float ProvisionsPercent = 0.0f;

	// Torpedoes remaining aboard.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 TorpedoesRemaining = 0;

	// Time since leaving port.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double PatrolSecondsElapsed = 0.0;

	// Burn provisions for time passed.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ConsumeProvisions(float Days);

	// True when provisions/ammo/mission say the patrol is over.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool ShouldReturnToPort();

};
