// ADiveStation — Dive station: planes, depth orders, depth-keeping.
// (M1-04 — an operable station: OrderDepth/OrderPeriscopeDepth/OrderSurfaced
//  forward to the boat's dive model (ASubmarinePawn); the boat's depth-keep
//  loop flies the planes. Works with TrimAndDivePlanes conceptually; the M1
//  boat owns the dive math in FSubmarineDynamics (Submarine/SubmarineDynamics.h).)
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "Submarine/SubmarineDynamics.h"
#include "DiveStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ADiveStation : public AStationBase
{
	GENERATED_BODY()

public:
	ADiveStation();

	// Ordered depth in metres (and kind of order).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Dive")
	float OrderedDepthMeters = 0.0f;

	// Last order kind: Surfaced / PeriscopeDepth / Depth.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim|Dive")
	ESubmarineDepthOrder DepthOrderKind = ESubmarineDepthOrder::Surfaced;

	// Order a depth in metres below the surface.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void OrderDepth(float DepthMeters);

	// Order periscope depth.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void OrderPeriscopeDepth();

	// Order surface (blow ballast, ride the waves).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void OrderSurfaced();

	// Order plane angles directly (seed values for the boat's plane order
	// holders; the depth-keep loop remains authoritative in M1).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	void OrderPlanes(float Bow, float Stern);

	// The boat this station controls.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Dive")
	class ASubmarinePawn* GetControlledBoat() const;
};
