// UElectricalSystem — Electrical plant: generation, distribution, battery (diesel boats).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Generators, switchboards, load and battery state. Damage can take out a bus and shed load; the player (or damage-control officer) decides what stays powered. On diesel boats the battery is life: everything submerged runs off it until the snorkel goes up.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ElectricalSystem.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UElectricalSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UElectricalSystem();

	// Battery charge, 0-100% (diesel boats; 100 on nuclear boats).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float BatteryPercent = 0.0f;

	// Current electrical load in kW.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float LoadKilowatts = 0.0f;

	// Shed a load bus after damage.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ShedLoad(FString BusId);

	// Current battery charge.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetBatteryPercent();

};
