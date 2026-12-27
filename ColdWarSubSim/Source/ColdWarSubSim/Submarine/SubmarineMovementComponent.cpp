// USubmarineMovementComponent — M1 helm-order carrier (see header).
#include "SubmarineMovementComponent.h"
#include "SubmarinePawn.h"

USubmarineMovementComponent::USubmarineMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USubmarineMovementComponent::ApplyRudder(float NewRudderAngle)
{
	RudderAngle = FMath::Clamp(NewRudderAngle, -35.0f, 35.0f);
}

void USubmarineMovementComponent::ApplyPlanes(float BowAngle, float SternAngle)
{
	BowPlaneAngle = FMath::Clamp(BowAngle, -20.0f, 20.0f);
	SternPlaneAngle = FMath::Clamp(SternAngle, -20.0f, 20.0f);
}

void USubmarineMovementComponent::UpdateMovement(float DeltaTime)
{
	// The pawn's tick calls TickDiveModel() with the ocean wave height at the
	// boat; there is nothing to integrate separately here in the M1 slice.
	TurnRateDegrees = 0.0f;
}
