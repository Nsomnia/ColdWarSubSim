// AHelmStation — stub implementation (skeleton, UE 5.8).
#include "Stations/HelmStation.h"

AHelmStation::AHelmStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHelmStation::SetRudder(float Angle)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AHelmStation::SetRudder not implemented."));
}

void AHelmStation::SetSpeed(float Knots)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AHelmStation::SetSpeed not implemented."));
}
