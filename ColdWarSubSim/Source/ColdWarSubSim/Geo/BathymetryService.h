// UBathymetryService — Bathymetry: depth under keel from the GEBCO raster (gameplay truth).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The ocean floor matters for gameplay — depth under keel, bottoming, sound propagation — more than for visuals. This service answers it from the CPU-side GEBCO raster, not from the rendered Landscape (which is low resolution in deep water by design). Also answers the local sound-speed profile inputs (depth, and later temperature/salinity) for the detection model.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Geo/GeodeticPosition.h"
#include "BathymetryService.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UBathymetryService : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UBathymetryService();

	// GEBCO grid resolution in use (~450 m at 15 arc-seconds).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double RasterCellSizeMeters = 0.0;

	// Sea-floor depth in metres below the surface at a position.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	double GetDepthUnderKeel(FGeodeticPosition Position);

	// Sound speed in m/s at a depth (thermocline model input).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	double GetSoundSpeedAtDepth(double DepthMeters);

};
