// UTrimAndDivePlanes — stub implementation (skeleton, UE 5.8).
#include "Submarine/TrimAndDivePlanes.h"

UTrimAndDivePlanes::UTrimAndDivePlanes()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UTrimAndDivePlanes::SetPlaneAngles(float Bow, float Stern)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UTrimAndDivePlanes::SetPlaneAngles not implemented."));
}

void UTrimAndDivePlanes::HoldDepth(float TargetDepth)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UTrimAndDivePlanes::HoldDepth not implemented."));
}
