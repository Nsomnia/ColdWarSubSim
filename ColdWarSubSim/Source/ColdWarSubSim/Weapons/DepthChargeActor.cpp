// ADepthChargeActor — stub implementation (skeleton, UE 5.8).
#include "Weapons/DepthChargeActor.h"

ADepthChargeActor::ADepthChargeActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADepthChargeActor::Drop(FVector Start)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ADepthChargeActor::Drop not implemented."));
}

void ADepthChargeActor::Detonate()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ADepthChargeActor::Detonate not implemented."));
}
