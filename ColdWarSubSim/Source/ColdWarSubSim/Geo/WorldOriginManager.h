// UWorldOriginManager — Origin rebasing: keep the player near the Unreal origin.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Watches the player's distance from the Unreal origin. Past the threshold (tens of km) it rebases the world origin (`UWorld::SetNewWorldOrigin`) and re-projects nearby content, so float precision never degrades on long voyages. Works with GeoCoordinateSubsystem, which owns the geodetic truth — rebasing never changes a geodetic position, only its Unreal view.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "WorldOriginManager.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UWorldOriginManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UWorldOriginManager();

	// Distance from origin that triggers a rebase (default 20000 m).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double RebaseThresholdMeters = 0.0;

	// Rebase if the player is past the threshold.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void CheckAndRebase();

	// True when the player is past the threshold.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool IsRebaseNeeded();

};
