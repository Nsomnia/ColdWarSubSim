// APeriscopeStation — Periscope station: attack and night scopes, observation, ranging.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Type 2F attack scope and Type 8B night scope (Nautilus fit). Observation, stadimeter ranging and TDC input. The periscope is the attack instrument — and a mast above the water that can be seen, radar-detected and shot at.
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "PeriscopeStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API APeriscopeStation : public AStationBase
{
	GENERATED_BODY()

public:
	APeriscopeStation();

	// True when a scope is up.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bScopeRaised = false;

	// Current scope bearing.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float BearingDegrees = 0.0f;

	// Raise the attack scope.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void RaiseScope();

	// Lower the scope.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void LowerScope();

	// Stadimeter range to the target under the wire.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float MeasureRangeStadimeter();

};
