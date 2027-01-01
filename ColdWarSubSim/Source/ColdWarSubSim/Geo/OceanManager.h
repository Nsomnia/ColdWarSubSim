// UOceanManager — Ocean interface: wave height, sea state, underwater rendering state.
// (UE 5.9 — built-in Water plugin backend for WTR-01/WTR-02 (verified 2026-12-24) plus a
//  plugin-free procedural swell fallback (written, not yet compiled) for worlds with no water body.
//  The game's single interface to the ocean (built-in Water plugin for the M1 slice; Oceanology later if DEC-02 approves). Answers wave height at a position, owns the sea state (Beaufort scale, storm modes), and reports whether a point is below the wave-adjusted surface. Gameplay code asks this, never the plugin directly — so the ocean can be swapped without touching the boat or the AI.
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
	int32 SeaStateBeaufort = 3;

	// Global wave-height multiplier (storms, weather).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float WaveHeightScale = 1.0f;

	// Sea state (Beaufort) to significant wave height in centimetres (WMO table).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	static float GetSignificantWaveHeightCm(int32 Beaufort);

	// Wave height in cm at a local position (for buoyancy/physics), relative to the water plane.
	// Falls back to the procedural swell field when the world has no water body.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetWaveHeightAt(FVector UnrealPosition);

	// Set sea state and push it to the ocean plugin.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetSeaState(int32 Beaufort);

	// True when a position is below the (wave-adjusted) surface.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool IsUnderwater(FVector UnrealPosition);

	// Nearest water-body query for a position: returns false when no water body covers it.
	// WaveHeightCm is the wave offset above the water plane (0 when flat).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool QueryWaterAt(FVector UnrealPosition, FVector& OutSurfaceLocation, float& OutWaveHeightCm, float& OutDepthCm);

	// Wave height at a boat's bow and stern (WTR-02). The boat is at
	// BoatOriginCm heading YawDeg with HalfLengthCm from origin to bow/stern;
	// the queries sample the wave field at the bow and stern points on the
	// surface plane. Returns false when no water body covers the boat.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool SampleBoatWaveHeight(FVector BoatOriginCm, float YawDeg, float HalfLengthCm,
		float& OutBowWaveHeightCm, float& OutSternWaveHeightCm);

private:
	// First UWaterBodyComponent in the world matching a position (built-in Water plugin).
	class UWaterBodyComponent* FindWaterBodyAt(const FVector& UnrealPosition) const;

	// Plugin-free swell: four deep-water trains summed at the local position, sea level Z = 0.
	float ComputeSwellHeightCm(FVector UnrealPosition) const;
};
