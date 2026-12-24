// UGeoCoordinateSubsystem — Geodetic <-> Unreal coordinate conversion (the world-scale core).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The most important subsystem in the game. Converts between geodetic positions (lat/long/depth, double) and Unreal coordinates in the local ENU frame, via ECEF. Owns the reference origin (the lat/long the local frame is centred on) and works with WorldOriginManager when the origin is rebased. All navigation, campaign and AI code talks geodetic; only rendering talks Unreal.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Geo/GeodeticPosition.h"
#include "GeoCoordinateSubsystem.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UGeoCoordinateSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UGeoCoordinateSubsystem();

	// Lat/long the local ENU frame is centred on.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FGeodeticPosition ReferenceOrigin;

	// WGS84 mean radius used for conversions (6371000).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double EarthRadiusMeters = 0.0;

	// Project a geodetic position into the local ENU frame (cm).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FVector GeodeticToUnreal(FGeodeticPosition Position);

	// Inverse project a local position back to lat/long/depth.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FGeodeticPosition UnrealToGeodetic(FVector UnrealPosition);

	// Re-centre the local frame (called on origin rebase).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetReferenceOrigin(FGeodeticPosition NewOrigin);

};
