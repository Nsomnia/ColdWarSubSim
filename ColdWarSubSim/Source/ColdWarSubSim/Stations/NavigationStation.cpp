// ANavigationStation — stub implementation (skeleton, UE 5.8).
#include "Stations/NavigationStation.h"

ANavigationStation::ANavigationStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ANavigationStation::PlotFix(FGeodeticPosition Fix)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ANavigationStation::PlotFix not implemented."));
}

FGeodeticPosition ANavigationStation::GetDeadReckoningPosition()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ANavigationStation::GetDeadReckoningPosition not implemented."));
	return FGeodeticPosition();
}
