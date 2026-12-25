// AHelmStation — M1 operable helm: forwards orders to the boat (see header).
#include "HelmStation.h"
#include "Submarine/SubmarinePawn.h"
#include "Engine/World.h"
#include "EngineUtils.h"

AHelmStation::AHelmStation()
{
	PrimaryActorTick.bCanEverTick = true;
	StationName = TEXT("Helm");
}

ASubmarinePawn* AHelmStation::GetControlledBoat() const
{
	if (AActor* Root = GetAttachParentActor())
	{
		if (ASubmarinePawn* Boat = Cast<ASubmarinePawn>(Root))
		{
			return Boat;
		}
	}
	if (UWorld* World = GetWorld())
	{
		TActorIterator<ASubmarinePawn> It(World);
		if (It)
		{
			return *It;
		}
	}
	return nullptr;
}

void AHelmStation::SetRudder(float Angle)
{
	RudderAngle = FMath::Clamp(Angle, -35.0f, 35.0f);
	if (ASubmarinePawn* Boat = GetControlledBoat())
	{
		Boat->SetRudder(RudderAngle);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AHelmStation::SetRudder: no submarine in world; stored rudder %.1f"), RudderAngle);
	}
}

void AHelmStation::SetSpeed(float Knots)
{
	OrderedSpeedKnots = FMath::Max(0.0f, Knots);
	if (ASubmarinePawn* Boat = GetControlledBoat())
	{
		Boat->SetOrderedSpeed(OrderedSpeedKnots);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AHelmStation::SetSpeed: no submarine in world; stored speed %.1f kn"), OrderedSpeedKnots);
	}
}

void AHelmStation::SetCourse(float Degrees)
{
	OrderedCourseDegrees = FMath::UnwindDegrees(Degrees);
	if (ASubmarinePawn* Boat = GetControlledBoat())
	{
		Boat->SetOrderedCourse(OrderedCourseDegrees);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AHelmStation::SetCourse: no submarine in world; stored course %.1f"), OrderedCourseDegrees);
	}
}
