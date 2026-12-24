// ADiveStation — Dive station: planes, depth orders, depth-keeping.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Where the boat is dived. Bow/stern plane orders, depth orders, and the depth gauge. Works with BallastSystem and TrimAndDivePlanes — the dive officer flies the boat while the ballast panel sets its weight.
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "DiveStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ADiveStation : public AStationBase
{
	GENERATED_BODY()

public:
	ADiveStation();

	// Ordered depth in metres.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float OrderedDepthMeters = 0.0f;

	// Order a depth.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void OrderDepth(float DepthMeters);

	// Order plane angles directly.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void OrderPlanes(float Bow, float Stern);

};
