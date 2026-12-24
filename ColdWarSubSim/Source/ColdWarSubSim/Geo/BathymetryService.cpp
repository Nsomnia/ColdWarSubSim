// UBathymetryService — stub implementation (skeleton, UE 5.8).
#include "Geo/BathymetryService.h"

UBathymetryService::UBathymetryService()
{
}

double UBathymetryService::GetDepthUnderKeel(FGeodeticPosition Position)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UBathymetryService::GetDepthUnderKeel not implemented."));
	return 0.0;
}

double UBathymetryService::GetSoundSpeedAtDepth(double DepthMeters)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UBathymetryService::GetSoundSpeedAtDepth not implemented."));
	return 1500.0;
}
