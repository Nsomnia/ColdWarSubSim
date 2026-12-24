// UPropulsionSystem — stub implementation (skeleton, UE 5.8).
#include "Submarine/PropulsionSystem.h"

UPropulsionSystem::UPropulsionSystem()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPropulsionSystem::SetThrottle(float Percent)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UPropulsionSystem::SetThrottle not implemented."));
}

float UPropulsionSystem::GetCavitationLevel()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UPropulsionSystem::GetCavitationLevel not implemented."));
	return 0.0f;
}
