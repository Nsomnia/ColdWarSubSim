// ADeckGunActor — stub implementation (skeleton, UE 5.8).
#include "Weapons/DeckGunActor.h"

ADeckGunActor::ADeckGunActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADeckGunActor::FireAt(FVector Target)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ADeckGunActor::FireAt not implemented."));
}

bool ADeckGunActor::CanFire()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ADeckGunActor::CanFire not implemented."));
	return false;
}
