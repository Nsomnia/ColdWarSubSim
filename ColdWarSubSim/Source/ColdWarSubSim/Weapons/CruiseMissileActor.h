// ACruiseMissileActor — Cruise missile: surfaced-launch land attack (late window).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Early cruise missiles (Regulus on US boats, P-5 on Soviet Juliett/Echo): surfaced launch, slow to ready, and a statement of intent — the boat is on the surface, visible, for the whole countdown. Ballistic missiles are not a player system in this window.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Geo/GeodeticPosition.h"
#include "CruiseMissileActor.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ACruiseMissileActor : public AActor
{
	GENERATED_BODY()

public:
	ACruiseMissileActor();

	// Data-table ID of the missile.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString MissileId;

	// Target coordinates.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FGeodeticPosition TargetPosition;

	// Start the (slow, surfaced) launch sequence.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void BeginLaunchSequence();

	// Launch the missile.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Launch();

};
