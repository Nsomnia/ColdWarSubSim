// UGeoCoordinateSubsystem — WGS84 ECEF <-> ENU conversion (GEO-01, UE 5.9).
//
// Verified headless on Linux (UE 5.9.0) with the GEO-01 automation tests in
// Tests/Source/ColdWarSubSimTests/GeoCoordinateTests.cpp.
#include "GeoCoordinateSubsystem.h"

UGeoCoordinateSubsystem::UGeoCoordinateSubsystem()
{
	// Groton, CT — the M1 harbour slice origin (New London / Groton, 41.35 N, 71.95 W).
	ReferenceOrigin.Latitude = 41.35;
	ReferenceOrigin.Longitude = -71.95;
	ReferenceOrigin.DepthMeters = 0.0;
	EarthRadiusMeters = Wgs84SemiMajorMeters;
	RefreshOriginTrig();
}

void UGeoCoordinateSubsystem::RefreshOriginTrig()
{
	const double LatRad = FMath::DegreesToRadians(ReferenceOrigin.Latitude);
	const double LonRad = FMath::DegreesToRadians(ReferenceOrigin.Longitude);
	OriginSinLat = FMath::Sin(LatRad);
	OriginCosLat = FMath::Cos(LatRad);
	OriginSinLon = FMath::Sin(LonRad);
	OriginCosLon = FMath::Cos(LonRad);
}

FVector UGeoCoordinateSubsystem::GeodeticToEcef(const FGeodeticPosition& Position)
{
	const double LatRad = FMath::DegreesToRadians(Position.Latitude);
	const double LonRad = FMath::DegreesToRadians(Position.Longitude);
	const double SinLat = FMath::Sin(LatRad);
	const double CosLat = FMath::Cos(LatRad);
	const double SinLon = FMath::Sin(LonRad);
	const double CosLon = FMath::Cos(LonRad);

	// Height above the ellipsoid is the negative of depth (depth positive down).
	const double Height = -Position.DepthMeters;
	const double E2 = Wgs84Flattening * (2.0 - Wgs84Flattening);
	const double N = Wgs84SemiMajorMeters / FMath::Sqrt(1.0 - E2 * SinLat * SinLat);

	return FVector(
		(N + Height) * CosLat * CosLon,
		(N + Height) * CosLat * SinLon,
		(N * (1.0 - E2) + Height) * SinLat);
}

FGeodeticPosition UGeoCoordinateSubsystem::EcefToGeodetic(const FVector& EcefMeters)
{
	// Bowring's iterative-free approximation is good to sub-millimetre on the
	// WGS84 ellipsoid near the surface; one Newton refinement keeps it exact
	// for deep ocean depths (a few km) and near the poles.
	const double X = EcefMeters.X;
	const double Y = EcefMeters.Y;
	const double Z = EcefMeters.Z;
	const double E2 = Wgs84Flattening * (2.0 - Wgs84Flattening);
	const double P = FMath::Sqrt(X * X + Y * Y);

	FGeodeticPosition Result;

	if (P < 1e-9)
	{
		// On the polar axis: longitude is undefined, latitude is +/-90.
		Result.Latitude = Z >= 0.0 ? 90.0 : -90.0;
		Result.Longitude = 0.0;
		Result.DepthMeters = Wgs84SemiMajorMeters * (1.0 - Wgs84Flattening) - FMath::Abs(Z);
		return Result;
	}

	// Bowring initial guess.
	const double B = Wgs84SemiMinorMeters;
	const double Ep2 = (Wgs84SemiMajorMeters * Wgs84SemiMajorMeters - B * B) / (B * B);
	const double Theta = FMath::Atan2(Z * Wgs84SemiMajorMeters, P * B);
	const double SinTheta = FMath::Sin(Theta);
	const double CosTheta = FMath::Cos(Theta);

	double Lat = FMath::Atan2(
		Z + Ep2 * B * SinTheta * SinTheta * SinTheta,
		P - E2 * Wgs84SemiMajorMeters * CosTheta * CosTheta * CosTheta);

	// One Newton iteration on the ellipsoid equation for robustness.
	{
		const double SinLat = FMath::Sin(Lat);
		const double CosLat = FMath::Cos(Lat);
		const double N = Wgs84SemiMajorMeters / FMath::Sqrt(1.0 - E2 * SinLat * SinLat);
		const double Height = P / CosLat - N;
		Lat = FMath::Atan2(Z, P * (1.0 - E2 * N / (N + Height)));
	}

	const double SinLat = FMath::Sin(Lat);
	const double CosLat = FMath::Cos(Lat);
	const double N = Wgs84SemiMajorMeters / FMath::Sqrt(1.0 - E2 * SinLat * SinLat);

	// Height above ellipsoid, positive up. Near the poles cos(Lat) -> 0 so use Z.
	const double Height = FMath::Abs(CosLat) > 1e-10
		? P / CosLat - N
		: Z / SinLat - N * (1.0 - E2);

	Result.Latitude = FMath::RadiansToDegrees(Lat);
	Result.Longitude = FMath::RadiansToDegrees(FMath::Atan2(Y, X));
	Result.DepthMeters = -Height;
	return Result;
}

FVector UGeoCoordinateSubsystem::EcefToEnuMeters(const FVector& EcefMeters, const FGeodeticPosition& Origin)
{
	const FVector OriginEcef = GeodeticToEcef(Origin);
	const FVector Delta = EcefMeters - OriginEcef;

	const double LatRad = FMath::DegreesToRadians(Origin.Latitude);
	const double LonRad = FMath::DegreesToRadians(Origin.Longitude);
	const double SinLat = FMath::Sin(LatRad);
	const double CosLat = FMath::Cos(LatRad);
	const double SinLon = FMath::Sin(LonRad);
	const double CosLon = FMath::Cos(LonRad);

	// Standard ECEF -> ENU rotation:
	//   East  = -sinLon * dX + cosLon * dY
	//   North = -sinLat*cosLon * dX - sinLat*sinLon * dY + cosLat * dZ
	//   Up    =  cosLat*cosLon * dX + cosLat*sinLon * dY + sinLat * dZ
	const double East = -SinLon * Delta.X + CosLon * Delta.Y;
	const double North = -SinLat * CosLon * Delta.X - SinLat * SinLon * Delta.Y + CosLat * Delta.Z;
	const double Up = CosLat * CosLon * Delta.X + CosLat * SinLon * Delta.Y + SinLat * Delta.Z;

	return FVector(East, North, Up);
}

FVector UGeoCoordinateSubsystem::EnuMetersToEcef(const FVector& EnuMeters, const FGeodeticPosition& Origin)
{
	const FVector OriginEcef = GeodeticToEcef(Origin);

	const double LatRad = FMath::DegreesToRadians(Origin.Latitude);
	const double LonRad = FMath::DegreesToRadians(Origin.Longitude);
	const double SinLat = FMath::Sin(LatRad);
	const double CosLat = FMath::Cos(LatRad);
	const double SinLon = FMath::Sin(LonRad);
	const double CosLon = FMath::Cos(LonRad);

	const double East = EnuMeters.X;
	const double North = EnuMeters.Y;
	const double Up = EnuMeters.Z;

	// Transpose of the ECEF -> ENU rotation (orthonormal matrix).
	const double Dx = -SinLon * East - SinLat * CosLon * North + CosLat * CosLon * Up;
	const double Dy = CosLon * East - SinLat * SinLon * North + CosLat * SinLon * Up;
	const double Dz = CosLat * North + SinLat * Up;

	return OriginEcef + FVector(Dx, Dy, Dz);
}

FVector UGeoCoordinateSubsystem::EnuMetersToUnrealCm(const FVector& EnuMeters)
{
	// Unreal axes: X = north, Y = east, Z = up; metres -> centimetres.
	return FVector(EnuMeters.Y, EnuMeters.X, EnuMeters.Z) * 100.0;
}

FVector UGeoCoordinateSubsystem::UnrealCmToEnuMeters(const FVector& UnrealCm)
{
	const FVector Meters = UnrealCm / 100.0;
	// Undo X/Y swap: East = Unreal Y, North = Unreal X, Up = Unreal Z.
	return FVector(Meters.Y, Meters.X, Meters.Z);
}

FVector UGeoCoordinateSubsystem::GeodeticToUnreal(FGeodeticPosition Position)
{
	const FVector Ecef = GeodeticToEcef(Position);
	const FVector Enu = EcefToEnuMeters(Ecef, ReferenceOrigin);
	return EnuMetersToUnrealCm(Enu);
}

FGeodeticPosition UGeoCoordinateSubsystem::UnrealToGeodetic(FVector UnrealPosition)
{
	const FVector Enu = UnrealCmToEnuMeters(UnrealPosition);
	const FVector Ecef = EnuMetersToEcef(Enu, ReferenceOrigin);
	return EcefToGeodetic(Ecef);
}

void UGeoCoordinateSubsystem::SetReferenceOrigin(FGeodeticPosition NewOrigin)
{
	ReferenceOrigin = NewOrigin;
	RefreshOriginTrig();
}
