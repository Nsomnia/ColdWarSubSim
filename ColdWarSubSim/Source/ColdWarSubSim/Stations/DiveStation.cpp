// ADiveStation — M1 operable dive station: forwards depth orders to the boat.
#include "DiveStation.h"
#include "Submarine/SubmarinePawn.h"
#include "Engine/World.h"
#include "EngineUtils.h"

ADiveStation::ADiveStation()
{
	PrimaryActorTick.bCanEverTick = true;
	StationName = TEXT("Dive");
}

ASubmarinePawn* ADiveStation::GetControlledBoat() const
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

void ADiveStation::OrderDepth(float DepthMeters)
{
	OrderedDepthMeters = FMath::Clamp(DepthMeters, 0.0f, 200.0f);
	DepthOrderKind = (OrderedDepthMeters <= 0.0f) ? ESubmarineDepthOrder::Surfaced : ESubmarineDepthOrder::Depth;
	if (ASubmarinePawn* Boat = GetControlledBoat())
	{
		Boat->SetOrderedDepth(OrderedDepthMeters);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ADiveStation::OrderDepth: no submarine in world; stored depth %.1f m"), OrderedDepthMeters);
	}
}

void ADiveStation::OrderPeriscopeDepth()
{
	OrderedDepthMeters = 0.0f;
	DepthOrderKind = ESubmarineDepthOrder::PeriscopeDepth;
	if (ASubmarinePawn* Boat = GetControlledBoat())
	{
		Boat->OrderPeriscopeDepth();
		OrderedDepthMeters = Boat->OrderedDepthMeters;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ADiveStation::OrderPeriscopeDepth: no submarine in world"));
	}
}

void ADiveStation::OrderSurfaced()
{
	OrderedDepthMeters = 0.0f;
	DepthOrderKind = ESubmarineDepthOrder::Surfaced;
	if (ASubmarinePawn* Boat = GetControlledBoat())
	{
		Boat->OrderSurfaced();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ADiveStation::OrderSurfaced: no submarine in world"));
	}
}

void ADiveStation::OrderPlanes(float Bow, float Stern)
{
	if (ASubmarinePawn* Boat = GetControlledBoat())
	{
		Boat->SetPlaneAngles(Bow, Stern);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ADiveStation::OrderPlanes: no submarine in world"));
	}
}
