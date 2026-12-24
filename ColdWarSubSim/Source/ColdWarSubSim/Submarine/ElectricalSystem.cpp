// UElectricalSystem — stub implementation (skeleton, UE 5.8).
#include "Submarine/ElectricalSystem.h"

UElectricalSystem::UElectricalSystem()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UElectricalSystem::ShedLoad(FString BusId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UElectricalSystem::ShedLoad not implemented."));
}

float UElectricalSystem::GetBatteryPercent()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UElectricalSystem::GetBatteryPercent not implemented."));
	return 100.0f;
}
