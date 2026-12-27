// USubmarineMovementComponent — Boat movement: surfaced/submerged handling, planes, rudder, drag.
// (M1-04 — drives the boat with FSubmarineDynamicsModel (SubmarineDynamics.h):
//  the M1 slice is a 2.5D dive model owned by the pawn's tick; this component
//  carries the helm orders (rudder, planes) and holds the last-known vertical
//  rate. M2/WTR-03 replaces the model with NWH DWP2 (DEC-03) behind the same
//  ApplyRudder/ApplyPlanes/UpdateMovement surface.)
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PawnMovementComponent.h"
#include "SubmarineMovementComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API USubmarineMovementComponent : public UPawnMovementComponent
{
	GENERATED_BODY()

public:
	USubmarineMovementComponent();

	// Top speed for this boat (data-table value), knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float MaxSpeedKnots = 24.0f;

	// Turn rate at the current speed, deg/s.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float TurnRateDegrees = 0.0f;

	// Current rudder angle, -35 .. +35 degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float RudderAngle = 0.0f;

	// Current bow plane angle, degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float BowPlaneAngle = 0.0f;

	// Current stern plane angle, degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float SternPlaneAngle = 0.0f;

	// Set rudder angle (-35 to +35 degrees).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ApplyRudder(float NewRudderAngle);

	// Set bow/stern plane angles.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ApplyPlanes(float BowAngle, float SternAngle);

	// Integrate motion for one tick (called by the pawn after the ocean query;
	// kept for API compatibility and for callers that drive the component directly).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void UpdateMovement(float DeltaTime);
};
