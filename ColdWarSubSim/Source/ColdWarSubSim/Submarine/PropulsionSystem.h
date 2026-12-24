// UPropulsionSystem — Propulsion: shafts, turbines, throttle, cavitation and noise.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Shaft RPM, turbine load and throttle, per shaft. Speed is ordered here and achieved by the movement component. Noise — the detection model's currency — is produced here: cavitation at high speed, machinery tonals, and the difference between a quiet 5 kn and a loud 20 kn. Diesel boats also manage batteries and the snorkel state here; nuclear boats report reactor steam demand to ReactorSystem.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PropulsionSystem.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UPropulsionSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UPropulsionSystem();

	// Current shaft revolutions per minute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float ShaftRPM = 0.0f;

	// Ordered speed in knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float OrderedKnots = 0.0f;

	// Set throttle 0-100% (all ahead flank is 100).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetThrottle(float Percent);

	// Cavitation intensity 0-1 (drives noise + detectability).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetCavitationLevel();

};
