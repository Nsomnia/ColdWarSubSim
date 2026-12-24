// UCrewSystem — stub implementation (skeleton, UE 5.8).
#include "Submarine/CrewSystem.h"

UCrewSystem::UCrewSystem()
{
	PrimaryComponentTick.bCanEverTick = true;
}

float UCrewSystem::GetDepartmentSkill(FString Department)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UCrewSystem::GetDepartmentSkill not implemented."));
	return 0.5f;
}

void UCrewSystem::ApplyFatigue(float Hours)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UCrewSystem::ApplyFatigue not implemented."));
}

void UCrewSystem::PromoteCrewMember(FString CrewId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UCrewSystem::PromoteCrewMember not implemented."));
}
