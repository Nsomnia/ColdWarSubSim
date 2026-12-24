// AStationBase — stub implementation (skeleton, UE 5.8).
#include "Stations/StationBase.h"

AStationBase::AStationBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AStationBase::Interact()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AStationBase::Interact not implemented."));
}

void AStationBase::AssignOfficer(FString OfficerId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AStationBase::AssignOfficer not implemented."));
}

float AStationBase::GetEffectiveness()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AStationBase::GetEffectiveness not implemented."));
	return 1.0f;
}
