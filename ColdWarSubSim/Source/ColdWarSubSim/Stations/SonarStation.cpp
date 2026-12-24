// ASonarStation — stub implementation (skeleton, UE 5.8).
#include "Stations/SonarStation.h"

ASonarStation::ASonarStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASonarStation::PingActive()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ASonarStation::PingActive not implemented."));
}

void ASonarStation::StartTracking(int32 ContactId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ASonarStation::StartTracking not implemented."));
}

float ASonarStation::GetContactBearing(int32 ContactId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ASonarStation::GetContactBearing not implemented."));
	return 0.0f;
}
