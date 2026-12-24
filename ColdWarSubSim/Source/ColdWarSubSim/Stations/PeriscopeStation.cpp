// APeriscopeStation — stub implementation (skeleton, UE 5.8).
#include "Stations/PeriscopeStation.h"

APeriscopeStation::APeriscopeStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APeriscopeStation::RaiseScope()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: APeriscopeStation::RaiseScope not implemented."));
}

void APeriscopeStation::LowerScope()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: APeriscopeStation::LowerScope not implemented."));
}

float APeriscopeStation::MeasureRangeStadimeter()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: APeriscopeStation::MeasureRangeStadimeter not implemented."));
	return 0.0f;
}
