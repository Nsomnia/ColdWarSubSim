// AColdWarGameState — Game state: replicated war state (date, front, contact picture).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The shared, replicated view of the war: campaign date, which theatre the player is in, and the contact picture the player is allowed to see. Single-player first; replication is kept so Wolfpack-style co-op stations remain possible later.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ColdWarGameState.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AColdWarGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AColdWarGameState();

	// Mirrored campaign clock for UI/replication (see GameTimeSubsystem).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double CampaignSeconds = 0.0;

	// Number of contacts currently in the player's picture.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 ContactsKnown = 0;

	// Rebuild the known-contact count from ContactManager.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void UpdateContactPicture();

	// Campaign date as '8 Mar 1961, 13:00'.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FString GetCampaignDateString();

};
