// UGeoCoordinateSubsystem — Geodetic <-> Unreal coordinate conversion (the world-scale core).
// (UE 5.9 — GEO-01 verified headless 2026-12-24.
//  The most important subsystem in the game. Converts between geodetic positions (lat/long/depth, double) and Unreal coordinates in the local ENU frame, via ECEF. Owns the reference origin (the lat/long the local frame is centred on) and works with WorldOriginManager when the origin is rebased. All navigation, campaign and AI code talks geodetic; only rendering talks Unreal.
//
//  Frame mapping (Unreal conventions: X forward/north, Y right/east, Z up):
//      Unreal X (cm) = East  (m) * 100
//      Unreal Y (cm) = North (m) * 100
//      Unreal Z (cm) = Up    (m) * 100   (Up = -DepthMeters; depth is positive down)
//  Math is WGS84 (a = 6378137 m, f = 1/298.257223563); ECEF values stay in
//  metres in double precision until the final ENU -> Unreal conversion.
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

	// WGS84 semi-major axis (metres), exposed for tooling and docs.
	static constexpr double Wgs84SemiMajorMeters = 6378137.0;
	// WGS84 flattening (1 / 298.257223563).
	static constexpr double Wgs84Flattening = 1.0 / 298.257223563;
	// WGS84 semi-minor axis (metres), derived from a and f.
	static constexpr double Wgs84SemiMinorMeters = Wgs84SemiMajorMeters * (1.0 - Wgs84Flattening);

	// Lat/long the local ENU frame is centred on.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FGeodeticPosition ReferenceOrigin;

	// WGS84 semi-major axis used for conversions (metres).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double EarthRadiusMeters = Wgs84SemiMajorMeters;

	// Geodetic (deg, deg, depth m) -> ECEF (metres). WGS84 ellipsoid.
	static FVector GeodeticToEcef(const FGeodeticPosition& Position);

	// ECEF (metres) -> geodetic (deg, deg, depth m, depth positive down).
	static FGeodeticPosition EcefToGeodetic(const FVector& EcefMeters);

	// ECEF (metres) -> local ENU offsets (metres) relative to a geodetic origin.
	static FVector EcefToEnuMeters(const FVector& EcefMeters, const FGeodeticPosition& Origin);

	// Local ENU offsets (metres) relative to a geodetic origin -> ECEF (metres).
	static FVector EnuMetersToEcef(const FVector& EnuMeters, const FGeodeticPosition& Origin);

	// Project a geodetic position into the local ENU frame (cm).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FVector GeodeticToUnreal(FGeodeticPosition Position);

	// Inverse project a local position back to lat/long/depth.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FGeodeticPosition UnrealToGeodetic(FVector UnrealPosition);

	// Re-centre the local frame (called on origin rebase).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetReferenceOrigin(FGeodeticPosition NewOrigin);

private:
	// Cached trig for ReferenceOrigin so tight loops (AI, rendering) do not
	// recompute sin/cos per conversion. Refreshed by SetReferenceOrigin().
	double OriginSinLat = 0.0;
	double OriginCosLat = 1.0;
	double OriginSinLon = 0.0;
	double OriginCosLon = 1.0;
	void RefreshOriginTrig();

	// ENU metres -> Unreal cm (axis mapping: X=East, Y=North, Z=Up).
	static FVector EnuMetersToUnrealCm(const FVector& EnuMeters);
	// Unreal cm -> ENU metres.
	static FVector UnrealCmToEnuMeters(const FVector& UnrealCm);
};
