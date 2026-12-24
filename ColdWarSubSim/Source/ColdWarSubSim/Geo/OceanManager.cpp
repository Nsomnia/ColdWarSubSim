// UOceanManager — stub implementation (skeleton, UE 5.8).
#include "Geo/OceanManager.h"

UOceanManager::UOceanManager()
{
}

float UOceanManager::GetWaveHeightAt(FVector UnrealPosition)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UOceanManager::GetWaveHeightAt not implemented."));
	return 0.0f;
}

void UOceanManager::SetSeaState(int32 Beaufort)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UOceanManager::SetSeaState not implemented."));
}

bool UOceanManager::IsUnderwater(FVector UnrealPosition)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UOceanManager::IsUnderwater not implemented."));
	return false;
}
