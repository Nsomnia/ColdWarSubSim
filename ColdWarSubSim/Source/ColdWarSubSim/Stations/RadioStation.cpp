// ARadioStation — stub implementation (skeleton, UE 5.8).
#include "Stations/RadioStation.h"

ARadioStation::ARadioStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARadioStation::TransmitReport(FString Message)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ARadioStation::TransmitReport not implemented."));
}

int32 ARadioStation::ReadMessages()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ARadioStation::ReadMessages not implemented."));
	return 0;
}
