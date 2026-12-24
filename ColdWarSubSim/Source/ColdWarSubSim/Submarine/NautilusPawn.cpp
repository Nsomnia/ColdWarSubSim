// ANautilusPawn — stub implementation (skeleton, UE 5.8).
#include "Submarine/NautilusPawn.h"

ANautilusPawn::ANautilusPawn()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ANautilusPawn::ScramReactor()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ANautilusPawn::ScramReactor not implemented."));
}

bool ANautilusPawn::CanSnorkel()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ANautilusPawn::CanSnorkel not implemented."));
	return false;
}
