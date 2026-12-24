// ASurfaceShipAIController — AI captain of a surface ship: convoys, screens, escort attacks.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Convoy routing with escorts in screen positions, zig-zag patterns, and escort behaviour: investigate sonar contacts with a search pattern, attack with depth charges / hedgehog / ASROC (1961+), and call aircraft. Task-group composition is data, not code.
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "SurfaceShipAIController.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ASurfaceShipAIController : public AAIController
{
	GENERATED_BODY()

public:
	ASurfaceShipAIController();

	// Convoy/task-group ID this ship belongs to.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString GroupId;

	// 'Screen', 'Investigate', 'Attack', 'Transit'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString CurrentTask;

	// Leave station and search a datum.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void InvestigateContact(int32 ContactId);

	// Attack a contact with ASW weapons.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void AttackContact(int32 ContactId);

};
