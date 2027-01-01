// ASubmarinePawn — M1 boat: FSubmarineDynamics model driven by the stations
// and UOceanManager (see header and Docs/Design/16-Boat-Dive-Model.md).
#include "SubmarinePawn.h"
#include "Geo/OceanManager.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"

ASubmarinePawn::ASubmarinePawn()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	AutoPossessPlayer = EAutoReceiveInput::Disabled;

	// Movable scene root: the dive model drives the pawn's transform every
	// tick, and the Nautilus FBX parts are attached to it. Without a root
	// component a placed pawn has nothing to attach to (and SetActorTransform
	// silently refuses to move it).
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootScene->SetMobility(EComponentMobility::Movable);
	RootComponent = RootScene;
}

void ASubmarinePawn::BeginPlay()
{
	Super::BeginPlay();
	// Seed the model from the placed transform: the FBX parts are modelled in
	// the boat frame (origin midships at the design waterline, X bow, Z up —
	// SourceAssets/Boats/USS_Nautilus_SSN571/README.md) and are attached to
	// this pawn, so actor location = boat origin.
	Dynamics.LocationCm = GetActorLocation();
	Dynamics.YawDeg = GetActorRotation().Yaw;
	Dynamics.DepthOrderKind = ESubmarineDepthOrder::Surfaced;
	Dynamics.bOnSurface = true;
	SyncExportedState();
}

void ASubmarinePawn::SetOrderedDepth(float NewDepth)
{
	SubmarineDynamics::OrderDepth(Dynamics, DynamicsTuning, NewDepth);
	SyncExportedState();
}

void ASubmarinePawn::OrderSurfaced()
{
	SubmarineDynamics::OrderSurfaced(Dynamics, DynamicsTuning);
	SyncExportedState();
}

void ASubmarinePawn::OrderPeriscopeDepth()
{
	SubmarineDynamics::OrderPeriscopeDepth(Dynamics, DynamicsTuning);
	SyncExportedState();
}

void ASubmarinePawn::SetOrderedSpeed(float Knots)
{
	Dynamics.OrderedSpeedKnots = FMath::Clamp(Knots, 0.0f, DynamicsTuning.MaxSpeedKnots);
	SyncExportedState();
}

void ASubmarinePawn::SetOrderedCourse(float Degrees)
{
	OrderedCourseDegrees = FMath::UnwindDegrees(Degrees);
	bHasCourseOrder = true;
}

void ASubmarinePawn::SetRudder(float NewRudderAngleDeg)
{
	// Manual helm: cancels a course order (the helmsman has the conn).
	bHasCourseOrder = false;
	Dynamics.RudderAngleDeg = FMath::Clamp(NewRudderAngleDeg, -DynamicsTuning.MaxRudderAngleDeg, DynamicsTuning.MaxRudderAngleDeg);
	SyncExportedState();
}

void ASubmarinePawn::SetPlaneAngles(float Bow, float Stern)
{
	// Manual plane orders are recorded; the depth-keep loop in the model
	// recalculates the planes each step (manual planes are M1-04 follow-up).
	BowPlaneAngleDeg = FMath::Clamp(Bow, -DynamicsTuning.PlaneMaxAngleDeg, DynamicsTuning.PlaneMaxAngleDeg);
	SternPlaneAngleDeg = FMath::Clamp(Stern, -DynamicsTuning.PlaneMaxAngleDeg, DynamicsTuning.PlaneMaxAngleDeg);
}

void ASubmarinePawn::TickDiveModel(float DeltaTime, float SurfaceHeightCm, float WaterDepthMeters)
{
	SubmarineDynamics::Step(Dynamics, DynamicsTuning, SurfaceHeightCm, WaterDepthMeters, DeltaTime);
	SyncExportedState();
	// Move the actor (and therefore the attached FBX parts): X/Y/Z from the
	// model state, yaw from the model heading. In a plain world without a
	// physics scene, SetActorLocation on a non-movable actor can be refused
	// silently, so the transform is set directly as well (teleport semantics
	// — the boat is not a rigid body in M1).
	SetActorTransform(FTransform(FRotator(0.0f, Dynamics.YawDeg, 0.0f), Dynamics.LocationCm), false, nullptr, ETeleportType::TeleportPhysics);
}

void ASubmarinePawn::SyncExportedState()
{
	SpeedKnots = Dynamics.SpeedCmPerS / DynamicsTuning.KnotsToCmPerS;
	DepthMeters = Dynamics.DepthMeters;
	CourseDegrees = FMath::UnwindDegrees(Dynamics.YawDeg);
	OrderedSpeedKnots = Dynamics.OrderedSpeedKnots;
	OrderedDepthMeters = Dynamics.OrderedDepthMeters;
	DepthOrderKind = Dynamics.DepthOrderKind;
	bOnSurface = Dynamics.bOnSurface;
	bDepthKeepActive = Dynamics.bDepthKeepActive;
	RudderAngleDeg = Dynamics.RudderAngleDeg;
	BowPlaneAngleDeg = Dynamics.BowPlaneAngleDeg;
	SternPlaneAngleDeg = Dynamics.SternPlaneAngleDeg;
	MainBallastPercent = Dynamics.MainBallastPercent;
}

void ASubmarinePawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Direct course order: turn toward the ordered course at the helm rate.
	if (bHasCourseOrder)
	{
		const float Delta = FMath::FindDeltaAngleDegrees(Dynamics.YawDeg, OrderedCourseDegrees);
		if (FMath::Abs(Delta) <= 0.25f)
		{
			Dynamics.YawDeg = OrderedCourseDegrees;
			bHasCourseOrder = false;
		}
		else
		{
			const float MaxStep = DynamicsTuning.MaxYawRateDegPerS * DeltaSeconds;
			Dynamics.YawDeg = FMath::UnwindDegrees(Dynamics.YawDeg + FMath::Clamp(Delta, -MaxStep, MaxStep));
		}
	}

	// Ocean query: the wave surface and water depth at the boat come from
	// UOceanManager (R8 — never the Water plugin directly). The ocean is
	// queried at the boat's X/Y on the surface plane (z = 0): the Water
	// plugin's "closest" query is not a containment test and the M1 sea is an
	// infinite plane (Docs/14 §WTR-01). The boat's surface height follows the
	// wave at midships, damped by the bow/stern wave-height sample (WTR-02):
	// the origin rides the mean of the bow and stern wave heights.
	const float HalfLengthCm = 4900.0f; // Nautilus 98.05 m overall -> 49.0 m half-length
	float SurfaceZCm = 0.0f;
	float WaterDepthMeters = 0.0f;
	if (UWorld* World = GetWorld())
	{
		if (UOceanManager* Ocean = World->GetSubsystem<UOceanManager>())
		{
			FVector Surface;
			float WaveCm = 0.0f;
			float DepthCm = 0.0f;
			const FVector Origin(Dynamics.LocationCm.X, Dynamics.LocationCm.Y, 0.0);
			if (Ocean->QueryWaterAt(Origin, Surface, WaveCm, DepthCm))
			{
				WaterDepthMeters = DepthCm / 100.0f;
				float BowWave = 0.0f;
				float SternWave = 0.0f;
				if (Ocean->SampleBoatWaveHeight(Origin, Dynamics.YawDeg, HalfLengthCm, BowWave, SternWave))
				{
					SurfaceZCm = 0.5f * (BowWave + SternWave);
					BowWaveHeightCm = BowWave;
					SternWaveHeightCm = SternWave;
				}
				else
				{
					SurfaceZCm = static_cast<float>(Surface.Z);
				}
			}
		}
	}

	TickDiveModel(DeltaSeconds, SurfaceZCm, WaterDepthMeters);
}

float ASubmarinePawn::GetDepthUnderKeel()
{
	// Bathymetry is not wired in the M1 slice (UBathymetryService is GEO-05,
	// terrain is GEO-02): -1 = unknown until then.
	return -1.0f;
}
