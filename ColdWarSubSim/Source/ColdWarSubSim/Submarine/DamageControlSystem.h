// UDamageControlSystem — Damage control: flooding, fire, casualties, repairs, spare parts.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  What happens when things go wrong: flooding by compartment, fire, equipment breakdowns, casualties, and the repair parties that fix them — if the spares are aboard and the crew is fit. A breakdown with no spare part and no backup system ends the patrol (see Docs/02-Game-Design.md). Damage is per-system and per-compartment, never a single hit-point pool.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DamageControlSystem.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UDamageControlSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UDamageControlSystem();

	// Spare parts remaining (loaded before sailing).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 SparePartsAboard = 0;

	// Register damage from combat or breakdown.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ReportDamage(FString Compartment, FString System, float Severity);

	// Assign a repair party (consumes spares and crew time).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void StartRepair(FString System);

	// Flooding in a compartment, 0-100%.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetFloodingPercent(FString Compartment);

};
