// AWeaponsStation — Weapons station: tube loading, weapon selection, firing.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The torpedo room's business end from the control room: weapon selection, tube loading state, flood/equalise, and fire. Reload times are real and crew-skill dependent; a torpedoman's active ability can speed them up for a while (see Docs/02-Game-Design.md).
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "WeaponsStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AWeaponsStation : public AStationBase
{
	GENERATED_BODY()

public:
	AWeaponsStation();

	// Currently selected torpedo tube (1-6 on Nautilus).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 SelectedTube = 0;

	// Select a torpedo tube.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SelectTube(int32 Tube);

	// Load a weapon into a tube.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void LoadTube(int32 Tube, FString WeaponId);

	// Fire the selected tube.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void FireTube(int32 Tube);

};
