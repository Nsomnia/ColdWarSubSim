// ANavigationStation — Navigation / chart table: dead reckoning, fixes, plotting.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The chart table is the strategic UI: coastline, bathymetry, contacts, patrol area and time-compression controls. Dead reckoning, fixes and plotting happen here — the navigator's skill sets how accurate the plotted position is.
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "Geo/GeodeticPosition.h"
#include "NavigationStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ANavigationStation : public AStationBase
{
	GENERATED_BODY()

public:
	ANavigationStation();

	// The navigator's plotted (estimated) position.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FGeodeticPosition PlottedPosition;

	// Plot a navigation fix.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void PlotFix(FGeodeticPosition Fix);

	// Current dead-reckoning position.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FGeodeticPosition GetDeadReckoningPosition();

};
