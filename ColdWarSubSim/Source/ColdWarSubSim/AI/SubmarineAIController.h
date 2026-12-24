// ASubmarineAIController — AI captain of an enemy (or friendly) submarine.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Drives a submarine pawn through the same systems the player uses: transit, patrol, attack (approach, TMA, firing doctrine), evasion (go deep, go quiet, use the layer, knuckle turns). Soviet doctrine in the window is aggressive but noisy; NATO doctrine is quieter and more patient — the difference is data (see DT_Submarines.csv and the AI tables), not a reskin.
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "SubmarineAIController.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ASubmarineAIController : public AAIController
{
	GENERATED_BODY()

public:
	ASubmarineAIController();

	// Doctrine data ID ('SovietAggressive', 'NATOQuiet').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString DoctrineId;

	// 'Transit', 'Patrol', 'Attack', 'Evade'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString CurrentTask;

	// Assign a task (transit / patrol / attack / evade).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetTask(FString Task);

	// Begin an attack on a contact.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void AttackContact(int32 ContactId);

	// Break contact: deep, quiet, use the layer.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Evade();

};
