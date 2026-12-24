// UDetectionModel — Detection model: who hears whom, at what range, and why.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The probability engine behind the whole game. Detection per sensor per tick, driven by source level (speed, depth, machinery, class tonals), transmission loss (range, frequency, sound-speed profile and thermocline), receiver quality and operator skill, sea state, and counter-detection: active sonar, radar and radio reveal the emitter. The 2015 thermocline test project is the seed for the sound-speed model (see Docs/03-World-Ocean.md).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DetectionModel.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UDetectionModel : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UDetectionModel();

	// Reference detection range for calibration.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float BaseDetectionRangeMeters = 0.0f;

	// Per-tick passive detection probability 0-1.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float PassiveDetectionProbability(int32 SensorId, int32 TargetId);

	// Active sonar range in metres.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float ActiveDetectionRange(int32 SensorId);

	// Chance the emitter is itself detected this tick.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float CounterDetectionProbability(int32 EmitterId);

};
