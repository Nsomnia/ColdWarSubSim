// UBallastSystem — stub implementation (skeleton, UE 5.8).
#include "Submarine/BallastSystem.h"

UBallastSystem::UBallastSystem()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UBallastSystem::FloodMainBallast()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UBallastSystem::FloodMainBallast not implemented."));
}

void UBallastSystem::BlowMainBallast()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UBallastSystem::BlowMainBallast not implemented."));
}

void UBallastSystem::EmergencyBlow()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UBallastSystem::EmergencyBlow not implemented."));
}

float UBallastSystem::GetBuoyancyState()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UBallastSystem::GetBuoyancyState not implemented."));
	return 0.0f;
}
