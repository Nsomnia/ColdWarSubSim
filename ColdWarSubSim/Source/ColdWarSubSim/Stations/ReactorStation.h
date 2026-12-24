// AReactorStation — Reactor station: rods, plant monitoring, SCRAM.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The reactor control panel: rod position, primary pressure and temperature, steam demand. The player-facing side of ReactorSystem. On lower difficulties the engineer officer runs it; on Subnut the player watches the numbers.
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "ReactorStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AReactorStation : public AStationBase
{
	GENERATED_BODY()

public:
	AReactorStation();

	// Control-rod position shown on the panel.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float RodPositionPercent = 0.0f;

	// Move the control rods from the panel.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetRods(float Percent);

	// SCRAM from the panel.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Scram();

};
