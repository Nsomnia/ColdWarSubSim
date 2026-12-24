// USubmarineMovementComponent — Boat movement: surfaced/submerged handling, planes, rudder, drag.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Turns helm, plane and throttle orders into motion. Surfaced and submerged handling differ: buoyancy, trim, plane authority and speed are functions of depth, speed and ballast state. At low speed the boat is sluggish on the planes; at high speed it is twitchy. Works with the hydrodynamics plugin (NWH DWP2) when installed; falls back to the simple model here until then.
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

	// Top speed for this boat (data-table value).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float MaxSpeedKnots = 0.0f;

	// Turn rate at current speed.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float TurnRateDegrees = 0.0f;

	// Set rudder angle (-35 to +35 degrees).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ApplyRudder(float RudderAngle);

	// Set bow/stern plane angles.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ApplyPlanes(float BowAngle, float SternAngle);

	// Integrate motion for one tick.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void UpdateMovement(float DeltaTime);

};
