// ADiveStation — stub implementation (skeleton, UE 5.8).
#include "Stations/DiveStation.h"

ADiveStation::ADiveStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADiveStation::OrderDepth(float DepthMeters)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ADiveStation::OrderDepth not implemented."));
}

void ADiveStation::OrderPlanes(float Bow, float Stern)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ADiveStation::OrderPlanes not implemented."));
}
