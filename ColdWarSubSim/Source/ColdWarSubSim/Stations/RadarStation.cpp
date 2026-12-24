// ARadarStation — stub implementation (skeleton, UE 5.8).
#include "Stations/RadarStation.h"

ARadarStation::ARadarStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARadarStation::RaiseMast()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ARadarStation::RaiseMast not implemented."));
}

void ARadarStation::LowerMast()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ARadarStation::LowerMast not implemented."));
}

int32 ARadarStation::SweepContacts()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ARadarStation::SweepContacts not implemented."));
	return 0;
}
