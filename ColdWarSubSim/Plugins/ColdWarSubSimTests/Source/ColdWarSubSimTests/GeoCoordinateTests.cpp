// GeoCoordinateTests — automation tests for UGeoCoordinateSubsystem (GEO-01).
//
// Run headless:
//   UnrealEditor-Cmd <proj>.uproject -ExecCmds="Automation RunTests ColdWarSubSim.Geo;" \
//       -unattended -nullrhi -log
// Verified on UE 5.9.0 (Linux), 2026-12-24.
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Geo/GeoCoordinateSubsystem.h"
#include "Geo/GeodeticPosition.h"

namespace
{
	// Independent reference: WGS84 geodetic -> ECEF, written from the NGA
	// formula (no shared code with the implementation) so a typo in the
	// subsystem cannot hide inside a round-trip test.
	FVector RefGeodeticToEcef(double LatDeg, double LonDeg, double HeightM)
	{
		const double A = 6378137.0;
		const double F = 1.0 / 298.257223563;
		const double E2 = F * (2.0 - F);
		const double Lat = FMath::DegreesToRadians(LatDeg);
		const double Lon = FMath::DegreesToRadians(LonDeg);
		const double SinLat = FMath::Sin(Lat);
		const double CosLat = FMath::Cos(Lat);
		const double N = A / FMath::Sqrt(1.0 - E2 * SinLat * SinLat);
		return FVector(
			(N + HeightM) * CosLat * FMath::Cos(Lon),
			(N + HeightM) * CosLat * FMath::Sin(Lon),
			(N * (1.0 - E2) + HeightM) * SinLat);
	}

	// Distance in metres between two geodetic points (haversine on the mean
	// radius; accurate to ~0.3% at these distances, plenty for a 1 m gate).
	double GeodeticDistanceMeters(const FGeodeticPosition& A, const FGeodeticPosition& B)
	{
		const double R = 6371000.0;
		const double Lat1 = FMath::DegreesToRadians(A.Latitude);
		const double Lat2 = FMath::DegreesToRadians(B.Latitude);
		const double DLat = Lat2 - Lat1;
		const double DLon = FMath::DegreesToRadians(B.Longitude - A.Longitude);
		const double H = FMath::Sin(DLat * 0.5) * FMath::Sin(DLat * 0.5)
			+ FMath::Cos(Lat1) * FMath::Cos(Lat2) * FMath::Sin(DLon * 0.5) * FMath::Sin(DLon * 0.5);
		return 2.0 * R * FMath::Asin(FMath::Min(1.0, FMath::Sqrt(H)));
	}

	FGeodeticPosition MakeGeo(double Lat, double Lon, double Depth = 0.0)
	{
		FGeodeticPosition P;
		P.Latitude = Lat;
		P.Longitude = Lon;
		P.DepthMeters = Depth;
		return P;
	}

	// The subsystem is ClassWithin GameInstance, so it cannot be spawned into
	// the transient package. All conversion math is static and takes an explicit
	// origin, so tests call the helpers directly with a lightweight holder.
	struct FTestOrigin
	{
		FGeodeticPosition Origin;
		FVector ToUnreal(const FGeodeticPosition& P) const
		{
			const FVector Ecef = UGeoCoordinateSubsystem::GeodeticToEcef(P);
			const FVector Enu = UGeoCoordinateSubsystem::EcefToEnuMeters(Ecef, Origin);
			return FVector(Enu.Y, Enu.X, Enu.Z) * 100.0;
		}
		FGeodeticPosition ToGeodetic(const FVector& UnrealCm) const
		{
			const FVector M = UnrealCm / 100.0;
			const FVector Ecef = UGeoCoordinateSubsystem::EnuMetersToEcef(FVector(M.Y, M.X, M.Z), Origin);
			return UGeoCoordinateSubsystem::EcefToGeodetic(Ecef);
		}
	};

	FTestOrigin MakeSubsystem(const FGeodeticPosition& Origin)
	{
		FTestOrigin H;
		H.Origin = Origin;
		return H;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGeoCoordinateRoundTripTest,
	"ColdWarSubSim.Geo.RoundTrip",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FGeoCoordinateRoundTripTest::RunTest(const FString& Parameters)
{
	const FGeodeticPosition Origins[] = {
		MakeGeo(41.35, -71.95),      // Groton
		MakeGeo(0.0, 0.0),           // equator / prime meridian
		MakeGeo(89.9, 0.0),          // near north pole
		MakeGeo(-89.9, 0.0),         // near south pole
		MakeGeo(0.0, 179.999),       // antimeridian, east side
		MakeGeo(0.0, -179.999),      // antimeridian, west side
	};

	for (const FGeodeticPosition& Origin : Origins)
	{
		FTestOrigin Sub = MakeSubsystem(Origin);
		// Points up to ~500 km away in 8 compass directions and at depth,
		// kept inside the valid lat range [-90, 90] and lon [-180, 180].
		const double DLat = 500000.0 / 111320.0; // 500 km in degrees latitude
		const double LonScale = FMath::Max(0.05, FMath::Cos(FMath::DegreesToRadians(Origin.Latitude)));
		const double DLon = 500000.0 / (111320.0 * LonScale);
		auto ClampLat = [](double V) { return FMath::Clamp(V, -90.0, 90.0); };
		auto WrapLon = [](double V) { return V > 180.0 ? V - 360.0 : (V < -180.0 ? V + 360.0 : V); };
		const FGeodeticPosition Points[] = {
			Origin,
			MakeGeo(ClampLat(Origin.Latitude + DLat), Origin.Longitude, 0.0),
			MakeGeo(ClampLat(Origin.Latitude - DLat), Origin.Longitude, 250.0),
			MakeGeo(Origin.Latitude, WrapLon(Origin.Longitude + DLon), 0.0),
			MakeGeo(Origin.Latitude, WrapLon(Origin.Longitude - DLon), 0.0),
			MakeGeo(ClampLat(Origin.Latitude + DLat * 0.707), WrapLon(Origin.Longitude + DLon * 0.707), 120.0),
			MakeGeo(ClampLat(Origin.Latitude - DLat * 0.707), WrapLon(Origin.Longitude - DLon * 0.707), 6000.0),
		};

		for (const FGeodeticPosition& P : Points)
		{
			const FVector UnrealPos = Sub.ToUnreal(P);
			const FGeodeticPosition Back = Sub.ToGeodetic(UnrealPos);
			const double ErrMeters = GeodeticDistanceMeters(P, Back);
			const double DepthErr = FMath::Abs(P.DepthMeters - Back.DepthMeters);
			AddInfo(FString::Printf(TEXT("origin(%.4f,%.4f) point(%.4f,%.4f,%.1f) -> error %.4f m, depth %.4f m"),
				Origin.Latitude, Origin.Longitude, P.Latitude, P.Longitude, P.DepthMeters, ErrMeters, DepthErr));
			TestTrue(FString::Printf(TEXT("round-trip < 1 m (got %.4f m)"), ErrMeters), ErrMeters < 1.0);
			TestTrue(FString::Printf(TEXT("depth < 0.01 m (got %.4f m)"), DepthErr), DepthErr < 0.01);
		}
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGeoCoordinateEcefReferenceTest,
	"ColdWarSubSim.Geo.EcefMatchesReference",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FGeoCoordinateEcefReferenceTest::RunTest(const FString& Parameters)
{
	// Reference ECEF values (NGA WGS84 examples; see the math memo):
	//   lat 0, lon 0, h 0            -> (6378137, 0, 0)
	//   lat 90, lon 0, h 0           -> (0, 0, 6356752.314245)
	//   lat 45, lon 45, h 0          -> (3194419.145, 3194419.145, 4487348.409)
	//   lat 51.4778, lon -0.0015, h 46.7 (Greenwich) -> (3980610.296, -104.212, 4966861.059)
	struct FRef { double Lat; double Lon; double Depth; FVector Expected; };
	const FRef Refs[] = {
		{ 0.0, 0.0, 0.0, FVector(6378137.0, 0.0, 0.0) },
		{ 90.0, 0.0, 0.0, FVector(0.0, 0.0, 6356752.314245179) },
		{ 45.0, 45.0, 0.0, FVector(3194419.145, 3194419.145, 4487348.409) },
		{ 51.4778, -0.0015, -46.7, FVector(3980610.296, -104.212, 4966861.059) },
	};

	for (const FRef& R : Refs)
	{
		const FGeodeticPosition P = MakeGeo(R.Lat, R.Lon, R.Depth);
		const FVector Got = UGeoCoordinateSubsystem::GeodeticToEcef(P);
		const FVector Ref = RefGeodeticToEcef(R.Lat, R.Lon, -R.Depth);
		const double Err = (Got - Ref).Size();
		const double ErrExpected = (Got - R.Expected).Size();
		AddInfo(FString::Printf(TEXT("(%g,%g) ECEF error %.6f m vs formula, %.3f m vs NGA"), R.Lat, R.Lon, Err, ErrExpected));
		TestTrue(FString::Printf(TEXT("ECEF matches formula < 0.001 m (got %.6f)"), Err), Err < 0.001);
		TestTrue(FString::Printf(TEXT("ECEF matches NGA example < 1 m (got %.3f)"), ErrExpected), ErrExpected < 1.0);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGeoCoordinateEnuAxesTest,
	"ColdWarSubSim.Geo.EnuAxes",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FGeoCoordinateEnuAxesTest::RunTest(const FString& Parameters)
{
	const FGeodeticPosition Origin = MakeGeo(41.35, -71.95);
	FTestOrigin Sub = MakeSubsystem(Origin);

	// Half a degree of latitude at the origin ~ 55.5 km north. On the ellipsoid
	// the chord dips below the tangent plane by d^2/(2R) ~ 242 m, so Z is
	// negative but small; X must dominate and the lateral term is ~0 (meridian).
	const FVector North = Sub.ToUnreal(MakeGeo(Origin.Latitude + 0.5, Origin.Longitude));
	TestTrue(TEXT("north is +X"), North.X > 5500000.0 && FMath::Abs(North.Y) < 1.0);
	TestTrue(TEXT("north chord dip is small"), North.Z < 0.0 && North.Z > -30000.0);
	AddInfo(FString::Printf(TEXT("+0.5 deg lat -> %s cm"), *North.ToString()));

	// Half a degree of longitude at 41.35 N ~ 41.8 km east (cos(lat) scaled).
	// The parallel at constant latitude is not a great circle, so a small
	// north component (~121 m) appears; Y must dominate.
	const FVector East = Sub.ToUnreal(MakeGeo(Origin.Latitude, Origin.Longitude + 0.5));
	TestTrue(TEXT("east is +Y"), East.Y > 4100000.0 && FMath::Abs(East.X) < 20000.0);
	TestTrue(TEXT("east chord dip is small"), East.Z < 0.0 && East.Z > -20000.0);
	AddInfo(FString::Printf(TEXT("+0.5 deg lon -> %s cm"), *East.ToString()));

	// Deeper (depth positive down) is lower Unreal Z.
	const FVector Deep = Sub.ToUnreal(MakeGeo(Origin.Latitude, Origin.Longitude, 100.0));
	TestTrue(TEXT("depth lowers Z"), Deep.Z < -9900.0 && Deep.Z > -10100.0);
	TestTrue(TEXT("origin maps to zero"), Sub.ToUnreal(Origin).IsNearlyZero(1e-6));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGeoCoordinateOriginRebaseTest,
	"ColdWarSubSim.Geo.OriginRebase",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FGeoCoordinateOriginRebaseTest::RunTest(const FString& Parameters)
{
	const FGeodeticPosition OriginA = MakeGeo(41.35, -71.95);
	const FGeodeticPosition OriginB = MakeGeo(41.35, -70.85); // ~92 km east
	const FGeodeticPosition FixedPoint = MakeGeo(41.35, -71.4, 30.0);

	FTestOrigin Sub = MakeSubsystem(OriginA);
	const FVector Before = Sub.ToUnreal(FixedPoint);

	Sub.Origin = OriginB;
	const FVector After = Sub.ToUnreal(FixedPoint);

	// A rebase moves the origin; a fixed geodetic point moves in Unreal space
	// by the origin shift. The geodetic truth must not change.
	const FGeodeticPosition Back = Sub.ToGeodetic(After);
	const double Err = GeodeticDistanceMeters(FixedPoint, Back);
	AddInfo(FString::Printf(TEXT("before %s after %s geodetic err %.4f m"), *Before.ToString(), *After.ToString(), Err));
	TestTrue(FString::Printf(TEXT("after rebase, inverse still returns the fixed point (< 1 m, got %.4f)"), Err), Err < 1.0);
	TestTrue(TEXT("Unreal view moved with the origin"), (After - Before).Size() > 1000000.0);

	// Shifting the reference origin to the fixed point must map the point to zero.
	Sub.Origin = FixedPoint;
	TestTrue(TEXT("point at new origin maps to zero"), Sub.ToUnreal(FixedPoint).IsNearlyZero(1e-3));
	return true;
}
