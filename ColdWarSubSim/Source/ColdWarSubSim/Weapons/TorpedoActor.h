// ATorpedoActor — Torpedo: a weapon in the water (straight-runner or homing).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  A torpedo once fired: it runs its course at its speed and depth, straight or homing (Mk 37 from 1957), with a failure model — duds and circle-runners happened, and the player should fear them. Weapon data (speed, range, warhead) comes from DT_Torpedoes.csv, not from code.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TorpedoActor.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ATorpedoActor : public AActor
{
	GENERATED_BODY()

public:
	ATorpedoActor();

	// Data-table ID (MK14, MK16, MK37).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString WeaponId;

	// Running depth in metres.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float RunDepthMeters = 0.0f;

	// Running speed in knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float SpeedKnots = 0.0f;

	// Start the torpedo run.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Launch(FVector Start, FRotator Direction);

	// True when the torpedo has hit something.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool HasHitTarget();

	// Detonate the warhead.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Detonate();

};
