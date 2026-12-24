// AReactorStation — stub implementation (skeleton, UE 5.8).
#include "Stations/ReactorStation.h"

AReactorStation::AReactorStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AReactorStation::SetRods(float Percent)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AReactorStation::SetRods not implemented."));
}

void AReactorStation::Scram()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AReactorStation::Scram not implemented."));
}
