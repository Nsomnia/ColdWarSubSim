// UTorpedoTubeComponent — stub implementation (skeleton, UE 5.8).
#include "Weapons/TorpedoTubeComponent.h"

UTorpedoTubeComponent::UTorpedoTubeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UTorpedoTubeComponent::Load(FString WeaponId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UTorpedoTubeComponent::Load not implemented."));
}

void UTorpedoTubeComponent::FloodTube()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UTorpedoTubeComponent::FloodTube not implemented."));
}

bool UTorpedoTubeComponent::Fire()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UTorpedoTubeComponent::Fire not implemented."));
	return false;
}
