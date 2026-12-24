// AStationBase — Base class for every operable station in the boat.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  A station is a physical object in the boat that the player walks up to and uses: a helm, a sonar stack, a periscope. This base class owns the interaction (focus, use, leave), the station's officer assignment, and the skill modifier that officer applies. Every concrete station subclasses it and adds its own controls.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StationBase.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AStationBase : public AActor
{
	GENERATED_BODY()

public:
	AStationBase();

	// Display name, e.g. 'Helm'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString StationName;

	// Officer running this station when the player delegates.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString AssignedOfficerId;

	// True while the player is working this station.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bPlayerOperating = false;

	// Player starts/stops operating this station.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Interact();

	// Assign an officer to run this station.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void AssignOfficer(FString OfficerId);

	// How well this station performs (officer skill or 1.0 for the player).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetEffectiveness();

};
