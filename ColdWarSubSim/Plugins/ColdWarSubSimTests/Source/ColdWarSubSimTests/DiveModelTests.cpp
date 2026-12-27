// DiveModelTests — automation tests for the M1 dive/surface/depth-keep model
// (Submarine/SubmarineDynamics.h, task M1-04). Headless, no world needed:
// the model is pure math and driven here with a flat sea (wave height 0) and
// a 30 m-deep sea, matching the WTR_Spike ocean defaults.
//
// Verified on UE 5.9.0 (Linux), 2026-12-24.
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Submarine/SubmarineDynamics.h"

namespace
{
	// Run the model forward for `Seconds` at a 60 Hz-ish tick and return the state.
	FSubmarineDynamicsState RunFor(FSubmarineDynamicsState S, const FSubmarineDynamicsTuning& T,
		float Seconds, float SurfaceZCm = 0.0f, float SeaDepthMeters = 30.0f)
	{
		const float Dt = 1.0f / 30.0f;
		float TLeft = Seconds;
		while (TLeft > 1.0e-4f)
		{
			const float H = FMath::Min(Dt, TLeft);
			SubmarineDynamics::Step(S, T, SurfaceZCm, SeaDepthMeters, H);
			TLeft -= H;
		}
		return S;
	}

	FSubmarineDynamicsState MakeSurfacedBoat(const FSubmarineDynamicsTuning& T, float OrderedKn = 5.0f)
	{
		FSubmarineDynamicsState S;
		S.LocationCm = FVector(0.0, 0.0, 0.0);
		S.OrderedSpeedKnots = OrderedKn;
		S.SpeedCmPerS = OrderedKn * T.KnotsToCmPerS;
		S.DepthOrderKind = ESubmarineDepthOrder::Surfaced;
		S.bOnSurface = true;
		S.MainBallastPercent = 0.0f;
		return S;
	}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDiveModelPeriscopeTest,
	"ColdWarSubSim.Dive.PeriscopeDepth",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FDiveModelPeriscopeTest::RunTest(const FString& Parameters)
{
	FSubmarineDynamicsTuning T;
	FSubmarineDynamicsState S = MakeSurfacedBoat(T, 6.0f);

	TestTrue(TEXT("starts on the surface"), S.bOnSurface);
	TestEqual(TEXT("surface depth is 0 m"), S.DepthMeters, 0.0f, 0.01f);

	// Surfaced boat at 6 kn: order periscope depth.
	SubmarineDynamics::OrderPeriscopeDepth(S, T);
	S = RunFor(S, T, 120.0f);

	AddInfo(FString::Printf(TEXT("periscope: depth=%.2f m (target %.1f) vert=%.1f cm/s onSurface=%d ballast=%.0f%% yaw=%.1f"),
		S.DepthMeters, T.PeriscopeDepthMeters, S.VerticalSpeedCmPerS, S.bOnSurface ? 1 : 0, S.MainBallastPercent, S.YawDeg));

	TestFalse(TEXT("no longer on the surface"), S.bOnSurface);
	TestTrue(TEXT("settles at periscope depth (within 0.5 m)"),
		FMath::Abs(S.DepthMeters - T.PeriscopeDepthMeters) <= 0.5f);
	TestTrue(TEXT("ballast flooded"), S.MainBallastPercent > 99.0f);
	TestTrue(TEXT("boat moved forward along heading"), S.LocationCm.X > 100.0f);
	TestTrue(TEXT("boat stayed near origin Y (no rudder)"), FMath::Abs(S.LocationCm.Y) < 1.0f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDiveModelDiveAndSurfaceTest,
	"ColdWarSubSim.Dive.DiveSurfaceCycle",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FDiveModelDiveAndSurfaceTest::RunTest(const FString& Parameters)
{
	FSubmarineDynamicsTuning T;
	FSubmarineDynamicsState S = MakeSurfacedBoat(T, 8.0f);

	// Dive to 16 m, let it settle, then check.
	SubmarineDynamics::OrderDepth(S, T, 16.0f);
	S = RunFor(S, T, 180.0f);
	AddInfo(FString::Printf(TEXT("dive 16 m: depth=%.2f m vert=%.1f planes=%.1f/%.1f"),
		S.DepthMeters, S.VerticalSpeedCmPerS, S.BowPlaneAngleDeg, S.SternPlaneAngleDeg));
	TestTrue(TEXT("reaches 16 m (within 0.5 m)"), FMath::Abs(S.DepthMeters - 16.0f) <= 0.5f);
	TestTrue(TEXT("plane command neutral inside the dead-band"), FMath::Abs(S.BowPlaneAngleDeg) < 0.01f && FMath::Abs(S.SternPlaneAngleDeg) < 0.01f);

	// Go deeper: 25 m in a 30 m sea (floor at -3000 cm).
	SubmarineDynamics::OrderDepth(S, T, 25.0f);
	S = RunFor(S, T, 240.0f);
	AddInfo(FString::Printf(TEXT("dive 25 m: depth=%.2f m vert=%.1f"), S.DepthMeters, S.VerticalSpeedCmPerS));
	TestTrue(TEXT("reaches 25 m in a 30 m sea"), FMath::Abs(S.DepthMeters - 25.0f) <= 0.6f);

	// Floor clamp: order 60 m in a 30 m sea -> the boat stops at the floor.
	SubmarineDynamics::OrderDepth(S, T, 60.0f);
	S = RunFor(S, T, 60.0f, 0.0f, 30.0f);
	AddInfo(FString::Printf(TEXT("floor clamp: depth=%.2f m vert=%.1f"), S.DepthMeters, S.VerticalSpeedCmPerS));
	TestTrue(TEXT("never goes through the sea floor"), S.DepthMeters <= 30.0f + 0.05f);

	// Surface: blow ballast, planes up, ride the wave.
	SubmarineDynamics::OrderSurfaced(S, T);
	S = RunFor(S, T, 240.0f, 37.0f, 30.0f);
	AddInfo(FString::Printf(TEXT("surface: depth=%.2f m z=%.1f onSurface=%d ballast=%.0f%%"),
		S.DepthMeters, S.LocationCm.Z, S.bOnSurface ? 1 : 0, S.MainBallastPercent));
	TestTrue(TEXT("back on the surface"), S.bOnSurface);
	TestEqual(TEXT("origin rides the wave height (37 cm)"), static_cast<float>(S.LocationCm.Z), 37.0f, 0.5f);
	TestEqual(TEXT("depth 0 on the surface"), S.DepthMeters, 0.0f, 0.01f);
	TestTrue(TEXT("ballast blown"), S.MainBallastPercent <= 1.0f);

	// Surfaced speed cap: 21.5 kn.
	S.OrderedSpeedKnots = 30.0f;
	S = RunFor(S, T, 60.0f, 37.0f, 30.0f);
	AddInfo(FString::Printf(TEXT("surfaced cap: speed=%.2f kn"), S.SpeedCmPerS / T.KnotsToCmPerS));
	TestTrue(TEXT("surfaced speed capped at 21.5 kn"), S.SpeedCmPerS / T.KnotsToCmPerS <= 21.5f + 0.05f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDiveModelRudderTest,
	"ColdWarSubSim.Dive.RudderTurnsBoat",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FDiveModelRudderTest::RunTest(const FString& Parameters)
{
	FSubmarineDynamicsTuning T;
	FSubmarineDynamicsState S = MakeSurfacedBoat(T, 10.0f);

	// Full starboard rudder for 20 s: heading turns, path curves.
	S.RudderAngleDeg = 35.0f;
	S = RunFor(S, T, 20.0f);
	AddInfo(FString::Printf(TEXT("rudder 35: yaw=%.1f deg yawRate=%.2f deg/s pos=(%.0f, %.0f)"),
		S.YawDeg, S.YawRateDegPerS, S.LocationCm.X, S.LocationCm.Y));
	TestTrue(TEXT("boat turned"), FMath::Abs(S.YawDeg) > 10.0f);
	TestTrue(TEXT("turn direction matches rudder sign"), S.YawDeg > 0.0f);
	TestTrue(TEXT("boat moved off the X axis"), FMath::Abs(S.LocationCm.Y) > 100.0f);

	// No steerage at zero speed: rudder has no effect when stopped.
	FSubmarineDynamicsState Z = S;
	Z.SpeedCmPerS = 0.0f;
	Z.OrderedSpeedKnots = 0.0f;
	const float YawBefore = Z.YawDeg;
	Z.RudderAngleDeg = -35.0f;
	Z = RunFor(Z, T, 5.0f);
	TestTrue(TEXT("no turn without steerage way"), FMath::Abs(Z.YawDeg - YawBefore) < 0.05f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDiveModelSlowPlanesTest,
	"ColdWarSubSim.Dive.PlanesNeedSpeed",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FDiveModelSlowPlanesTest::RunTest(const FString& Parameters)
{
	FSubmarineDynamicsTuning T;

	// Slow boat (1 kn): the planes barely bite, so after a short time it is
	// still shallow, while a fast boat (12 kn) is already down. Over a long
	// time both reach the ordered depth — the slow boat simply takes longer.
	FSubmarineDynamicsState Slow = MakeSurfacedBoat(T, 1.0f);
	SubmarineDynamics::OrderPeriscopeDepth(Slow, T);
	Slow = RunFor(Slow, T, 10.0f);
	const float SlowDepth10 = Slow.DepthMeters;

	FSubmarineDynamicsState Fast = MakeSurfacedBoat(T, 12.0f);
	SubmarineDynamics::OrderPeriscopeDepth(Fast, T);
	Fast = RunFor(Fast, T, 10.0f);
	AddInfo(FString::Printf(TEXT("after 10 s: slow(1 kn) depth=%.2f m, fast(12 kn) depth=%.2f m"), SlowDepth10, Fast.DepthMeters));
	TestTrue(TEXT("fast boat dives faster than the slow boat"), Fast.DepthMeters > SlowDepth10 + 2.0f);

	Slow = RunFor(Slow, T, 180.0f);
	AddInfo(FString::Printf(TEXT("slow boat after 190 s: depth=%.2f m (target %.1f)"), Slow.DepthMeters, T.PeriscopeDepthMeters));
	TestTrue(TEXT("slow boat still gets to periscope depth eventually"),
		FMath::Abs(Slow.DepthMeters - T.PeriscopeDepthMeters) <= 0.6f);
	return true;
}
