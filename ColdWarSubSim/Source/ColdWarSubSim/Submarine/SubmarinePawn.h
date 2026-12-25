// ASubmarinePawn — Base submarine pawn: the boat in the world (player or AI).
// (M1-04 — the boat is moved by the FSubmarineDynamics model in
//  Submarine/SubmarineDynamics.h, a 2.5D dive/surface/depth-keep model driven
//  by the helm + dive stations and fed the wave-surface height by
//  UOceanManager (R8: gameplay never calls the Water plugin directly).
//  The M1 slice stands in for WTR-03 hydrodynamics; the same pawn API stays
//  when NWH DWP2 or a custom model replaces the math.)
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Geo/GeodeticPosition.h"
#include "Submarine/SubmarineDynamics.h"
#include "SubmarinePawn.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ASubmarinePawn : public APawn
{
	GENERATED_BODY()

public:
	ASubmarinePawn();

	// Authoritative position (lat/long/depth).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FGeodeticPosition GeodeticPosition;

	// Current speed in knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Boat")
	float SpeedKnots = 0.0f;

	// Current depth in metres (positive down; 0 when surfaced).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Boat")
	float DepthMeters = 0.0f;

	// Current course, 0-360.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Boat")
	float CourseDegrees = 0.0f;

	// Radiated noise level (dB) — the detection model's main input.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float NoiseLevel = 0.0f;

	// Ordered speed (knots) and the current dive order.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float OrderedSpeedKnots = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float OrderedDepthMeters = 0.0f;

	// Kind of the current dive order: Surfaced / PeriscopeDepth / Depth.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	ESubmarineDepthOrder DepthOrderKind = ESubmarineDepthOrder::Surfaced;

	// True while the boat rides the wave surface.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	bool bOnSurface = true;

	// True while the depth-keep loop is flying the planes.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	bool bDepthKeepActive = false;

	// Current helm rudder order, -35..+35 degrees.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float RudderAngleDeg = 0.0f;

	// Current plane orders, degrees (positive = bow up / rise).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float BowPlaneAngleDeg = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float SternPlaneAngleDeg = 0.0f;

	// Main ballast flood state, 0 (blown) .. 100 (flooded).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float MainBallastPercent = 0.0f;

	// Last bow/stern wave-height samples (cm) from UOceanManager (WTR-02).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float BowWaveHeightCm = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	float SternWaveHeightCm = 0.0f;

	// --- Helm / dive orders (called by the stations or by Blueprint) --------
	// Order an arbitrary depth in metres below the wave surface (0..200).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void SetOrderedDepth(float NewDepth);

	// Order the boat to the surface (blow ballast, ride the waves).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void OrderSurfaced();

	// Order periscope depth (sail/optics above the surface, hull dived).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void OrderPeriscopeDepth();

	// Order speed in knots.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Helm")
	void SetOrderedSpeed(float Knots);

	// Order a course (degrees): the boat turns toward it at the helm rate.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Helm")
	void SetOrderedCourse(float Degrees);

	// Helm rudder order, -35..+35 degrees.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Helm")
	void SetRudder(float NewRudderAngleDeg);

	// Manual bow/stern plane orders, degrees (depth-keep overrides them while
	// it is active; M1 keeps the depth-keep loop authoritative).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void SetPlaneAngles(float Bow, float Stern);

	// Runs one tick of the dive model against the given wave surface (cm) and
	// water depth (m; <= 0 = unknown). Advances the actor and the exported state.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Boat")
	void TickDiveModel(float DeltaTime, float SurfaceHeightCm, float WaterDepthMeters);

	// Sea-floor clearance via BathymetryService (GEO-05; -1 until wired).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Boat")
	float GetDepthUnderKeel();

	// Direct state access for tests and tools (no tick involved).
	const FSubmarineDynamicsState& GetDynamicsState() const { return Dynamics; }
	FSubmarineDynamicsState& GetMutableDynamicsState() { return Dynamics; }
	const FSubmarineDynamicsTuning& GetDynamicsTuning() const { return DynamicsTuning; }
	FSubmarineDynamicsTuning& GetMutableDynamicsTuning() { return DynamicsTuning; }

	// Tick: asks UOceanManager for the wave surface / depth at the boat, then
	// TickDiveModel.
	virtual void Tick(float DeltaSeconds) override;

	// Scene root (a SubmarinePawn is movable: the dive model drives its
	// transform every tick; attached FBX parts follow it).
	USceneComponent* GetRoot() const { return RootComponent; }

protected:
	virtual void BeginPlay() override;

	// Root scene component (created in the constructor, so the Blueprint and
	// every placed instance have a movable root).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	TObjectPtr<USceneComponent> RootScene;

	// Copy the model state into the Blueprint-readable mirrors above.
	void SyncExportedState();

	// Dive model tuning (knots, rates, periscope depth).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Boat")
	FSubmarineDynamicsTuning DynamicsTuning;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Boat")
	FSubmarineDynamicsState Dynamics;

	// Ordered course from SetOrderedCourse (deg); the tick turns toward it.
	UPROPERTY(BlueprintReadOnly, Category = "ColdWarSubSim|Helm")
	float OrderedCourseDegrees = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "ColdWarSubSim|Helm")
	bool bHasCourseOrder = false;
};
