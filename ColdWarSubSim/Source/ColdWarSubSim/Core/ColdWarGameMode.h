// AColdWarGameMode — Game mode: rules for a patrol session (win/lose, spawning the boat).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Owns the session rules: which boat the player commands, which theatre level is loaded, and what ends a patrol (mission complete, boat lost, player returns to port). Difficulty toggles are read from the save game here and handed to the systems that need them.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ColdWarGameMode.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AColdWarGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AColdWarGameMode();

	// Data-table ID of the player's boat (e.g. 'SSN571').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString PlayerBoatId;

	// Level loaded for the current theatre (e.g. 'GrotonHarbour').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString TheatreLevelName;

	// Spawn the player's boat and start the patrol clock.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void BeginPatrol();

	// End the patrol; hand results to the campaign manager.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void EndPatrol(bool bBoatSurvived);

	// Push difficulty toggles into the detection/AI/crew systems.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ApplyDifficultySettings();

};
