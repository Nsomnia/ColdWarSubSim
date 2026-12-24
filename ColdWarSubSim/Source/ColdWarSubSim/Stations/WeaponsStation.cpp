// AWeaponsStation — stub implementation (skeleton, UE 5.8).
#include "Stations/WeaponsStation.h"

AWeaponsStation::AWeaponsStation()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AWeaponsStation::SelectTube(int32 Tube)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AWeaponsStation::SelectTube not implemented."));
}

void AWeaponsStation::LoadTube(int32 Tube, FString WeaponId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AWeaponsStation::LoadTube not implemented."));
}

void AWeaponsStation::FireTube(int32 Tube)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: AWeaponsStation::FireTube not implemented."));
}
