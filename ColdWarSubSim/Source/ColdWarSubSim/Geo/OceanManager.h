// UOceanManager — Ocean interface: wave height, sea state, underwater rendering state.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The game's single interface to the ocean plugin (Oceanology; the built-in Water plugin for the M1 slice). Answers wave height at a position, owns the sea state (Beaufort scale, storm modes), and drives the underwater post-process (depth colour, fog, god rays). Gameplay code asks this, never the plugin directly — so the ocean can be swapped without touching the boat or the AI.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "OceanManager.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UOceanManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UOceanManager();

	// Current sea state, Beaufort 0-12.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 SeaStateBeaufort = 0;

	// Global wave-height multiplier (storms, weather).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float WaveHeightScale = 0.0f;

	// Wave height in cm at a local position (for buoyancy/physics).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetWaveHeightAt(FVector UnrealPosition);

	// Set sea state and push it to the ocean plugin.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetSeaState(int32 Beaufort);

	// True when a position is below the (wave-adjusted) surface.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool IsUnderwater(FVector UnrealPosition);

};
