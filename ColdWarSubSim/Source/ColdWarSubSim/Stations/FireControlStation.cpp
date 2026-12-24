// AFireControlStation — stub implementation (skeleton, UE 5.8).
#include "Stations/FireControlStation.h"

AFireControlStation::AFireControlStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFireControlStation::UpdateSolution(float Bearing, float Range)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AFireControlStation::UpdateSolution not implemented."));
}

float AFireControlStation::GetGyroAngle()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AFireControlStation::GetGyroAngle not implemented."));
	return 0.0f;
}

bool AFireControlStation::IsSolutionValid()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AFireControlStation::IsSolutionValid not implemented."));
	return false;
}
