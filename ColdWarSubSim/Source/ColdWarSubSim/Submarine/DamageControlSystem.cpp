// UDamageControlSystem — stub implementation (skeleton, UE 5.8).
#include "Submarine/DamageControlSystem.h"

UDamageControlSystem::UDamageControlSystem()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDamageControlSystem::ReportDamage(FString Compartment, FString System, float Severity)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UDamageControlSystem::ReportDamage not implemented."));
}

void UDamageControlSystem::StartRepair(FString System)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UDamageControlSystem::StartRepair not implemented."));
}

float UDamageControlSystem::GetFloodingPercent(FString Compartment)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UDamageControlSystem::GetFloodingPercent not implemented."));
	return 0.0f;
}
