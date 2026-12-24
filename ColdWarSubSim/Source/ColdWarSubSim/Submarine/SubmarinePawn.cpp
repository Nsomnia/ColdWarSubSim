// ASubmarinePawn — stub implementation (skeleton, UE 5.8).
#include "Submarine/SubmarinePawn.h"

ASubmarinePawn::ASubmarinePawn()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASubmarinePawn::SetOrderedDepth(float NewDepth)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ASubmarinePawn::SetOrderedDepth not implemented."));
}

void ASubmarinePawn::SetOrderedSpeed(float Knots)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ASubmarinePawn::SetOrderedSpeed not implemented."));
}

void ASubmarinePawn::SetOrderedCourse(float Degrees)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ASubmarinePawn::SetOrderedCourse not implemented."));
}

float ASubmarinePawn::GetDepthUnderKeel()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: ASubmarinePawn::GetDepthUnderKeel not implemented."));
	return 0.0f;
}
