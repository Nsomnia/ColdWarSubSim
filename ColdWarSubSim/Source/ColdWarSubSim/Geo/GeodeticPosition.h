// GeodeticPosition — authoritative position type (skeleton, UE 5.8).
//
// The whole game positions things in geodetic coordinates, not Unreal
// coordinates (see Docs/03-World-Ocean.md). A position is a latitude /
// longitude on the WGS84 ellipsoid plus a depth below the surface
// (positive down). Unreal coordinates are a *view* onto this state,
// produced by GeoCoordinateSubsystem for the local ENU frame.
#pragma once

#include "CoreMinimal.h"
#include "GeodeticPosition.generated.h"

USTRUCT(BlueprintType)
struct FGeodeticPosition
{
	GENERATED_BODY()

	// Latitude in degrees, -90 (south pole) to +90 (north pole).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Geodetic")
	double Latitude = 0.0;

	// Longitude in degrees, -180 to +180.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Geodetic")
	double Longitude = 0.0;

	// Depth below the surface in metres. Positive down; 0 = surface.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Geodetic")
	double DepthMeters = 0.0;

	// True when the coordinates are in range and finite.
	bool IsValid() const
	{
		return FMath::IsFinite(Latitude) && FMath::IsFinite(Longitude)
			&& FMath::IsFinite(DepthMeters)
			&& Latitude >= -90.0 && Latitude <= 90.0
			&& Longitude >= -180.0 && Longitude <= 180.0
			&& DepthMeters >= 0.0;
	}

	// Great-circle distance to another position in metres (haversine).
	// Depth is ignored: this is surface distance, for transit math.
	double SurfaceDistanceTo(const FGeodeticPosition& Other) const
	{
		const double Lat1 = FMath::DegreesToRadians(Latitude);
		const double Lat2 = FMath::DegreesToRadians(Other.Latitude);
		const double DLat = Lat2 - Lat1;
		const double DLon = FMath::DegreesToRadians(Other.Longitude - Longitude);
		const double A = FMath::Sin(DLat * 0.5) * FMath::Sin(DLat * 0.5)
			+ FMath::Cos(Lat1) * FMath::Cos(Lat2)
			* FMath::Sin(DLon * 0.5) * FMath::Sin(DLon * 0.5);
		return 2.0 * 6371000.0 * FMath::Asin(FMath::Sqrt(A));
	}
};
