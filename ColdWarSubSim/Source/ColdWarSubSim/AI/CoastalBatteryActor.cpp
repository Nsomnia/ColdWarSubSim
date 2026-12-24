// ACoastalBatteryActor — stub implementation (skeleton, UE 5.8).
#include "AI/CoastalBatteryActor.h"

ACoastalBatteryActor::ACoastalBatteryActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

bool ACoastalBatteryActor::CanEngage(FGeodeticPosition Target)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ACoastalBatteryActor::CanEngage not implemented."));
	return false;
}

void ACoastalBatteryActor::FireAt(FGeodeticPosition Target)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ACoastalBatteryActor::FireAt not implemented."));
}
