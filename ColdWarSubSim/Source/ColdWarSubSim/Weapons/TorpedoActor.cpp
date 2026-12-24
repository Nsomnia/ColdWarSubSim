// ATorpedoActor — stub implementation (skeleton, UE 5.8).
#include "Weapons/TorpedoActor.h"

ATorpedoActor::ATorpedoActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATorpedoActor::Launch(FVector Start, FRotator Direction)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ATorpedoActor::Launch not implemented."));
}

bool ATorpedoActor::HasHitTarget()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ATorpedoActor::HasHitTarget not implemented."));
	return false;
}

void ATorpedoActor::Detonate()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ATorpedoActor::Detonate not implemented."));
}
