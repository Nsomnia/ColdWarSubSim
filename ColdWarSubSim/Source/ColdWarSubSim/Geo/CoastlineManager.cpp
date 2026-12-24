// UCoastlineManager — stub implementation (skeleton, UE 5.8).
#include "Geo/CoastlineManager.h"

UCoastlineManager::UCoastlineManager()
{
}

double UCoastlineManager::DistanceToLandMeters(FGeodeticPosition Position)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UCoastlineManager::DistanceToLandMeters not implemented."));
	return 0.0;
}

FString UCoastlineManager::FindTheatreForPosition(FGeodeticPosition Position)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UCoastlineManager::FindTheatreForPosition not implemented."));
	return TEXT("");
}

bool UCoastlineManager::IsPositionOnLand(FGeodeticPosition Position)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UCoastlineManager::IsPositionOnLand not implemented."));
	return false;
}
