// UReactorSystem — stub implementation (skeleton, UE 5.8).
#include "Submarine/ReactorSystem.h"

UReactorSystem::UReactorSystem()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UReactorSystem::SetRodPosition(float Percent)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UReactorSystem::SetRodPosition not implemented."));
}

void UReactorSystem::Scram()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UReactorSystem::Scram not implemented."));
}

bool UReactorSystem::IsScrammed()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UReactorSystem::IsScrammed not implemented."));
	return false;
}
