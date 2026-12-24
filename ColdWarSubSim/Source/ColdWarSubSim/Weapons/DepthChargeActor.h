// ADepthChargeActor — Depth charge: the escort's answer (AI weapon, also a hazard).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  A depth charge in the water: it sinks to its set depth and detonates. The player's experience of it is the sound arriving through the hull and the boat shaking — damage is computed by proximity and depth, per compartment, in DamageControlSystem.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DepthChargeActor.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ADepthChargeActor : public AActor
{
	GENERATED_BODY()

public:
	ADepthChargeActor();

	// Detonation depth in metres.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float SetDepthMeters = 0.0f;

	// Sink rate in m/s.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float SinkRate = 0.0f;

	// Drop the charge from a ship or aircraft.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Drop(FVector Start);

	// Detonate at the set depth.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Detonate();

};
