// USubmarineMovementComponent — stub implementation (skeleton, UE 5.8).
#include "Submarine/SubmarineMovementComponent.h"

USubmarineMovementComponent::USubmarineMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USubmarineMovementComponent::ApplyRudder(float RudderAngle)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: USubmarineMovementComponent::ApplyRudder not implemented."));
}

void USubmarineMovementComponent::ApplyPlanes(float BowAngle, float SternAngle)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: USubmarineMovementComponent::ApplyPlanes not implemented."));
}

void USubmarineMovementComponent::UpdateMovement(float DeltaTime)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: USubmarineMovementComponent::UpdateMovement not implemented."));
}
