// UBallastSystem — Ballast: main ballast, trim/drain, negative tank, HPA blow/flood.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The dive system. Main ballast tanks flood to dive and blow (with 3,000 psi high-pressure air on Nautilus) to surface; trim and drain tanks set the boat's attitude; the negative tank gives a quick down. Flooding the wrong tank at the wrong time is a story, not a game-over screen — unless it is. On Landlubber difficulty this system runs automatically; on Subnut the player works it.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BallastSystem.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UBallastSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UBallastSystem();

	// Main ballast flood state, 0 (blown) to 100 (flooded).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float MainBallastPercent = 0.0f;

	// HPA remaining (3,000 psi full on Nautilus).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float HighPressureAirPsi = 0.0f;

	// Flood main ballast tanks (dive).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void FloodMainBallast();

	// Blow main ballast with HPA (surface).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void BlowMainBallast();

	// Emergency blow: all tanks, maximum rate.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void EmergencyBlow();

	// Net buoyancy: positive = boat rises, negative = sinks.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetBuoyancyState();

};
