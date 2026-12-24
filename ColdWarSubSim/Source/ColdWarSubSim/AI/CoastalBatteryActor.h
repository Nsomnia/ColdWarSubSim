// ACoastalBatteryActor — Coastal battery: fixed shore guns / Sopka missiles guarding a port.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  A fixed emplacement with a firing arc, ammunition and (for Sopka, 1958+) reload times. Gun batteries are lethal to a surfaced boat near a harbour mouth and useless against a submerged one — a reason to stay down on approach. Data comes from DT_CoastalBatteries.csv.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Geo/GeodeticPosition.h"
#include "CoastalBatteryActor.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ACoastalBatteryActor : public AActor
{
	GENERATED_BODY()

public:
	ACoastalBatteryActor();

	// Data-table ID (e.g. 'VOROSHILOV').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString BatteryId;

	// Maximum range in km.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float MaxRangeKm = 0.0f;

	// Rounds/missiles remaining.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 AmmoRemaining = 0;

	// True when the target is in arc, in range, and the battery is ready.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool CanEngage(FGeodeticPosition Target);

	// Fire at a target position.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void FireAt(FGeodeticPosition Target);

};
