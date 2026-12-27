// FSubmarineDynamicsModel — M1 dive/surface/depth-keep model (see header).
//
// Model summary (M1 slice, 2.5D):
//  - speed follows the ordered knots with accel/decel rates; surfaced cap 21.5 kn;
//  - heading follows the rudder (yaw rate scales with speed);
//  - the dive planes produce a vertical rate scaled by speed authority; while
//    diving the boats also sinks slightly from ballast weight when planes are
//    neutral and the boat is slow;
//  - depth-keep: a proportional plane controller drives the boat toward the
//    ordered depth and settles inside the dead-band;
//  - the boat rides the wave surface (origin Z = wave height) while surfaced,
//    cannot rise above it, and stops at the sea floor.
#include "SubmarineDynamics.h"

namespace
{
	const float KnotsToCmPerS = 51.4444444f;
	const float FixedStepS = 1.0f / 60.0f;

	// Proportional gain, vertical speed per metre of depth error (1/s).
	const float DepthKeepGain = 30.0f;
	// Ballast-weight sink, cm/s at full ballast and low plane authority.
	const float BallastSinkCmPerS = 45.0f;

	void StepFixed(FSubmarineDynamicsState& S, const FSubmarineDynamicsTuning& T, float SurfaceZCm, float SeaDepthMeters, float Dt)
	{
		const bool bWantsSurfaced = S.DepthOrderKind == ESubmarineDepthOrder::Surfaced;
		const float TargetDepthM = SubmarineDynamics::TargetDepthMeters(S, T);

		// --- ballast: auto-flood to dive, auto-blow to surface -------------
		if (bWantsSurfaced)
		{
			S.MainBallastPercent = FMath::Max(0.0f, S.MainBallastPercent - T.BallastBlowRatePercentPerS * Dt);
		}
		else
		{
			S.MainBallastPercent = FMath::Min(100.0f, S.MainBallastPercent + T.BallastFloodRatePercentPerS * Dt);
		}
		const float BallastFrac = S.MainBallastPercent / 100.0f;

		// --- speed through the water ---------------------------------------
		const float SpeedLimitKn = bWantsSurfaced ? T.SurfacedMaxSpeedKnots : T.MaxSpeedKnots;
		const float OrderedKn = FMath::Clamp(S.OrderedSpeedKnots, 0.0f, SpeedLimitKn);
		const float SpeedKn = S.SpeedCmPerS / KnotsToCmPerS;
		float NewSpeedKn = SpeedKn;
		if (OrderedKn > SpeedKn)
		{
			NewSpeedKn = FMath::Min(OrderedKn, SpeedKn + T.SpeedAccelKnotsPerS * Dt);
		}
		else if (OrderedKn < SpeedKn)
		{
			NewSpeedKn = FMath::Max(OrderedKn, SpeedKn - T.SpeedDecelKnotsPerS * Dt);
		}
		S.SpeedCmPerS = NewSpeedKn * KnotsToCmPerS;

		// --- heading from the rudder ----------------------------------------
		const float RudderFrac = FMath::Clamp(S.RudderAngleDeg / T.MaxRudderAngleDeg, -1.0f, 1.0f);
		const float Steerage = FMath::Clamp(NewSpeedKn / 6.0f, 0.0f, 1.0f);
		S.YawRateDegPerS = RudderFrac * T.MaxYawRateDegPerS * Steerage;
		S.YawDeg = FMath::UnwindDegrees(S.YawDeg + S.YawRateDegPerS * Dt);

		// --- plane authority: planes need speed -----------------------------
		const float Authority = FMath::Clamp(NewSpeedKn / T.PlaneAuthorityFullSpeedKn, 0.0f, 1.0f);

		// --- depth-keep controller -> plane order ---------------------------
		// The planes fly the boat toward the ordered depth; inside the
		// dead-band they return to neutral and the boat holds (a submerged
		// boat at neutral planes is assumed near-neutral trim in M1 — real
		// weight/buoyancy dynamics are WTR-03). Ballast weight only matters
		// while the boat is still flooding/blowing.
		float VertCmPerS = 0.0f;
		S.bDepthKeepActive = false;
		if (bWantsSurfaced)
		{
			S.BowPlaneAngleDeg = 0.0f;
			S.SternPlaneAngleDeg = 0.0f;
			if (S.LocationCm.Z < T.ReferenceZcm + SurfaceZCm - 0.5f)
			{
				// Rise to the surface at plane-rate (ballast is blowing too).
				VertCmPerS = T.MaxPlaneVerticalSpeedCmPerS * Authority;
			}
		}
		else
		{
			// Depth below the wave surface, metres (positive down).
			const float NowDepthM = (T.ReferenceZcm + SurfaceZCm - S.LocationCm.Z) / 100.0f;
			const float ErrM = TargetDepthM - NowDepthM; // + = need to go deeper
			if (FMath::Abs(ErrM) > T.DepthKeepToleranceM)
			{
				S.bDepthKeepActive = true;
				// Proportional: vertical rate = gain * error, clamped to the
				// plane's speed-dependent authority. Positive vertical rate =
				// rise; error positive means we need to sink. Below 0.25 kn
				// the planes do nothing (no steerage way).
				// At low speed the planes barely bite, so the controller may
				// command more than the plane authority (the planes saturate)
				// — that is what makes a slow boat sluggish on the planes.
				const float WantCmPerS = (NewSpeedKn > 0.25f)
					? -FMath::Clamp(ErrM * DepthKeepGain, -1.0f, 1.0f) * T.MaxPlaneVerticalSpeedCmPerS
					: 0.0f;
				VertCmPerS = WantCmPerS * Authority;
				const float PlaneFrac = FMath::Clamp(WantCmPerS / FMath::Max(1.0f, T.MaxPlaneVerticalSpeedCmPerS), -1.0f, 1.0f);
				// Positive plane order = bow up = rise (see header).
				S.BowPlaneAngleDeg = PlaneFrac * T.PlaneMaxAngleDeg;
				S.SternPlaneAngleDeg = PlaneFrac * T.PlaneMaxAngleDeg;
			}
			else
			{
				S.BowPlaneAngleDeg = 0.0f;
				S.SternPlaneAngleDeg = 0.0f;
			}
			// Ballast weight: the flooded boat is heavier than neutral; at low
			// speed it sinks slowly through the neutral planes (the planes must
			// hold the boat up once it has way on). Real buoyancy/trim dynamics
			// are WTR-03.
			if (NewSpeedKn > 0.25f)
			{
				VertCmPerS -= BallastSinkCmPerS * (1.0f - Authority);
			}
		}
		S.VerticalSpeedCmPerS = VertCmPerS;

		// --- integrate the origin -------------------------------------------
		const float YawRad = FMath::DegreesToRadians(S.YawDeg);
		S.LocationCm.X += FMath::Cos(YawRad) * S.SpeedCmPerS * Dt;
		S.LocationCm.Y += FMath::Sin(YawRad) * S.SpeedCmPerS * Dt;
		S.LocationCm.Z += VertCmPerS * Dt;

		// --- surface: the boat rides the wave; diving cannot rise above it --
		// SurfaceZCm is a wave OFFSET from the reference water level (the
		// Water plugin returns relative wave height, often negative), so the
		// world surface is ReferenceZ + wave. A surfaced boat follows the
		// wave surface while its ballast is blown; a dived boat can rise to
		// the surface but not above it, and becomes "on surface" when it
		// gets there with the ballast blown and the order set to surfaced.
		const float WorldSurfaceZ = T.ReferenceZcm + SurfaceZCm;
		if (S.LocationCm.Z > WorldSurfaceZ)
		{
			S.LocationCm.Z = WorldSurfaceZ;
			S.VerticalSpeedCmPerS = FMath::Min(0.0f, VertCmPerS);
		}
		const bool bAtSurface = S.LocationCm.Z >= WorldSurfaceZ - 1.0f;
		if (bAtSurface && bWantsSurfaced)
		{
			S.LocationCm.Z = WorldSurfaceZ;
			S.VerticalSpeedCmPerS = 0.0f;
			S.bOnSurface = S.MainBallastPercent <= 1.0f;
		}
		else
		{
			S.bOnSurface = false;
		}

		// --- sea floor -------------------------------------------------------
		if (SeaDepthMeters > 0.0f)
		{
			const float FloorZ = (T.ReferenceZcm + SurfaceZCm) - SeaDepthMeters * 100.0f;
			if (S.LocationCm.Z < FloorZ)
			{
				S.LocationCm.Z = FloorZ;
				S.VerticalSpeedCmPerS = FMath::Max(0.0f, VertCmPerS);
			}
		}

		// Depth below the wave surface, metres (positive down; 0 on the surface).
		S.DepthMeters = FMath::Max(0.0f, (T.ReferenceZcm + SurfaceZCm - S.LocationCm.Z) / 100.0f);

		// Cosmetic pitch: bow up while rising, bow down while sinking;
		// saturates at 6 degrees (not integrated into motion in M1).
		S.PitchDeg = FMath::Clamp(VertCmPerS / T.MaxPlaneVerticalSpeedCmPerS, -1.0f, 1.0f) * 6.0f;
	}
} // namespace

namespace SubmarineDynamics
{
	float TargetDepthMeters(const FSubmarineDynamicsState& S, const FSubmarineDynamicsTuning& T)
	{
		switch (S.DepthOrderKind)
		{
		case ESubmarineDepthOrder::Surfaced:
			return 0.0f;
		case ESubmarineDepthOrder::PeriscopeDepth:
			return T.PeriscopeDepthMeters;
		case ESubmarineDepthOrder::Depth:
			return FMath::Clamp(S.OrderedDepthMeters, 0.0f, T.MaxOrderedDepthMeters);
		}
		return 0.0f;
	}

	void OrderSurfaced(FSubmarineDynamicsState& S, const FSubmarineDynamicsTuning& T)
	{
		S.DepthOrderKind = ESubmarineDepthOrder::Surfaced;
		S.OrderedDepthMeters = 0.0f;
	}

	void OrderPeriscopeDepth(FSubmarineDynamicsState& S, const FSubmarineDynamicsTuning& T)
	{
		S.DepthOrderKind = ESubmarineDepthOrder::PeriscopeDepth;
		S.OrderedDepthMeters = T.PeriscopeDepthMeters;
	}

	void OrderDepth(FSubmarineDynamicsState& S, const FSubmarineDynamicsTuning& T, float DepthMeters)
	{
		S.DepthOrderKind = ESubmarineDepthOrder::Depth;
		S.OrderedDepthMeters = FMath::Clamp(DepthMeters, 0.0f, T.MaxOrderedDepthMeters);
	}

	void Step(FSubmarineDynamicsState& S, const FSubmarineDynamicsTuning& T, float SurfaceZCm, float SeaDepthMeters, float DeltaSeconds)
	{
		if (DeltaSeconds <= 0.0f || !FMath::IsFinite(DeltaSeconds))
		{
			return;
		}
		float Remaining = FMath::Min(DeltaSeconds, 1.0f); // never simulate more than 1 s per call
		while (Remaining > 1.0e-5f)
		{
			const float Dt = FMath::Min(FixedStepS, Remaining);
			StepFixed(S, T, SurfaceZCm, SeaDepthMeters, Dt);
			Remaining -= Dt;
		}
	}

} // namespace SubmarineDynamics
