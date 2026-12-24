// ARadarStation — Radar station: surface search, mast control, ESM.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Surface search radar and ESM. Raising the mast finds ships — and lets their ESM find you. Radar is for the surface and for periscope-depth peeks, not for the deep.
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "RadarStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ARadarStation : public AStationBase
{
	GENERATED_BODY()

public:
	ARadarStation();

	// True when the radar mast is up (exposes the boat).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bMastRaised = false;

	// Raise the radar mast.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void RaiseMast();

	// Lower the radar mast.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void LowerMast();

	// One radar sweep; returns contacts found.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	int32 SweepContacts();

};
