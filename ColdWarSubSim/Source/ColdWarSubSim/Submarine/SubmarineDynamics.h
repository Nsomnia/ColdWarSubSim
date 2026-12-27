// FSubmarineDynamicsModel — pure dive/hydrodynamics math for the M1 vertical slice.
//
// No UObjects, no world access: the boat state is a plain struct and the tick
// is a function of (state, controls, wave surface height, seconds). That lets
// automation tests exercise the dive / surface / depth-keep loop headlessly
// and lets M2/M3 replace the model with NWH DWP2 (DEC-03) without touching the
// pawn, the stations or the ocean interface (R8: gameplay talks to
// UOceanManager, never to the water plugin).
//
// Units: internal state is centimetres/seconds and metres (Unreal);
// controls keep the gameplay units on the station headers (knots, metres,
// degrees).
//
// The M1 model is a 2.5D dive model: the boat has a position (X, Y, Z), a
// yaw, a speed, and a vertical rate produced by the planes (which need
// speed) and by ballast weight. It does not simulate buoyancy forces or
// pitch/roll dynamics — that is WTR-03 (Docs/14 §WTR-01: buoyancy unproven).
#pragma once

#include "CoreMinimal.h"
#include "SubmarineDynamics.generated.h"

// How the boat is told where to go vertically.
UENUM(BlueprintType)
enum class ESubmarineDepthOrder : uint8
{
	// Ride the wave surface: origin held at the wave height, ballast blown.
	Surfaced,
	// Sail/optics just above the surface; origin held at the ordered depth.
	PeriscopeDepth,
	// Arbitrary depth below the wave surface (metres, positive down).
	Depth,
};

USTRUCT(BlueprintType)
struct FSubmarineDynamicsState
{
	GENERATED_BODY()

	// World position of the boat origin (midships at the design waterline), cm.
	FVector LocationCm = FVector::ZeroVector;

	// Heading, degrees (0 = +X).
	float YawDeg = 0.0f;

	// Speed through the water along the heading, cm/s.
	float SpeedCmPerS = 0.0f;

	// Vertical speed of the origin, cm/s (positive up). Derived; kept for
	// telemetry and tests.
	float VerticalSpeedCmPerS = 0.0f;

	// Ordered speed, knots (0 .. MaxSpeedKnots).
	float OrderedSpeedKnots = 0.0f;

	// Current yaw rate, deg/s (sign = rudder direction).
	float YawRateDegPerS = 0.0f;

	// Helm rudder order, -35 .. +35 degrees.
	float RudderAngleDeg = 0.0f;

	// Dive plane orders, degrees (positive bow plane = bow up = rise,
	// positive stern plane = stern down = bow up).
	float BowPlaneAngleDeg = 0.0f;
	float SternPlaneAngleDeg = 0.0f;

	// Main ballast flood, 0 (blown, light) .. 100 (flooded, heavy).
	float MainBallastPercent = 0.0f;

	// What the dive station asked for.
	ESubmarineDepthOrder DepthOrderKind = ESubmarineDepthOrder::Surfaced;
	float OrderedDepthMeters = 0.0f;

	// Depth of the boat origin below the wave surface, metres (positive down).
	// Zero while riding the surface.
	float DepthMeters = 0.0f;

	// True while the boat rides the wave surface (ballast blown, origin at
	// the wave height). False once diving/deep. Derived each step.
	bool bOnSurface = true;

	// Cosmetic hull attitude for the rendered model, degrees. Pitch positive
	// = bow up; the model derives it from the vertical rate.
	float PitchDeg = 0.0f;

	// True while the depth-keep loop is actively driving the planes.
	bool bDepthKeepActive = false;
};

// Tunables for the M1 slice. Defaults: USS Nautilus SSN-571 public figures
// where they exist (Content/Data/DT_Submarines.csv SSN571: 21-22 kn surfaced,
// 24 kn submerged, test depth ~213 m) with response values chosen so a player
// at 1x sees a dive, a periscope stop and a surface within seconds.
USTRUCT(BlueprintType)
struct FSubmarineDynamicsTuning
{
	GENERATED_BODY()

	// Speed (knots). Surfaced the boat is capped at SurfacedMaxSpeedKnots.
	float MaxSpeedKnots = 24.0f;
	float SurfacedMaxSpeedKnots = 21.5f;
	float KnotsToCmPerS = 51.4444444f;

	float SpeedAccelKnotsPerS = 1.2f;
	float SpeedDecelKnotsPerS = 1.8f;

	// Rudder: max angle and the yaw rate at full rudder and steady speed.
	float MaxRudderAngleDeg = 35.0f;
	float MaxYawRateDegPerS = 1.5f;

	// Planes: vertical rate reachable at full plane deflection, scaled by
	// speed authority min(1, speed / PlaneAuthorityFullSpeedKn).
	float MaxPlaneVerticalSpeedCmPerS = 450.0f;
	float PlaneAuthorityFullSpeedKn = 10.0f;
	float PlaneMaxAngleDeg = 20.0f;

	// Main ballast rates, percent per second. The M1 slice auto-floods to
	// dive and auto-blows to surface (the dive station has no ballast panel
	// yet; M1-04 needs the dive/surface loop first).
	float BallastFloodRatePercentPerS = 30.0f;
	float BallastBlowRatePercentPerS = 40.0f;

	// Depth-keeping dead-band in metres.
	float DepthKeepToleranceM = 0.25f;

	// Periscope depth: origin sits at this depth below the wave surface, so
	// the sail (bridge top ~10 m above origin, masts ~12.5 m) stays above the
	// water and the hull is under. M1 value — tune once the interior exists.
	float PeriscopeDepthMeters = 13.5f;

	// Safety: the boat refuses to order deeper than this (test depth, m).
	float MaxOrderedDepthMeters = 200.0f;

	// Reference water level (cm): the water plane the boat rides when
	// surfaced. The wave query returns heights relative to the water plane
	// (the Water plugin's FWaveInfo.Height is an offset, sometimes negative);
	// the world surface height is ReferenceZ + wave. The M1 maps put the
	// water plane at z = 0; UOceanManager::GetWaterPlaneZ could feed a
	// different value later.
	float ReferenceZcm = 0.0f;
};

namespace SubmarineDynamics
{
	// Advance by DeltaSeconds (internally fixed-stepped). SurfaceZCm is the
	// wave-surface height at the boat position (UOceanManager::GetWaveHeightAt).
	// SeaDepthMeters is the water depth under the boat (<= 0 = unknown/unlimited).
	COLDWARSUBSIM_API void Step(FSubmarineDynamicsState& State, const FSubmarineDynamicsTuning& Tuning,
		float SurfaceZCm, float SeaDepthMeters, float DeltaSeconds);

	// Order the boat to the wave surface.
	COLDWARSUBSIM_API void OrderSurfaced(FSubmarineDynamicsState& State, const FSubmarineDynamicsTuning& Tuning);

	// Order the boat to periscope depth.
	COLDWARSUBSIM_API void OrderPeriscopeDepth(FSubmarineDynamicsState& State, const FSubmarineDynamicsTuning& Tuning);

	// Order an arbitrary depth below the wave surface, in metres.
	COLDWARSUBSIM_API void OrderDepth(FSubmarineDynamicsState& State, const FSubmarineDynamicsTuning& Tuning, float DepthMeters);

	// Depth the current order is driving toward, metres below the wave
	// surface (0 when surfaced).
	COLDWARSUBSIM_API float TargetDepthMeters(const FSubmarineDynamicsState& State, const FSubmarineDynamicsTuning& Tuning);

} // namespace SubmarineDynamics
