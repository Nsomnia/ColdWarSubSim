// UColdWarGameInstance — Game instance: owns the campaign lifecycle and subsystem access.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Created once per session. Owns the save slot, hands the campaign manager and game-time subsystem to the rest of the game, and drives the main-menu -> patrol -> port flow. No per-frame logic lives here.
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ColdWarGameInstance.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UColdWarGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UColdWarGameInstance();

	// Save slot name, e.g. 'Campaign_US_01'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString ActiveSaveSlot;

	// True when starting a fresh campaign rather than loading.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bIsNewCampaign = false;

	// Side picked on the title screen: 'USA' or 'USSR'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString CampaignSide = TEXT("USA");

	// Starting boat picked on the title screen (data-table ID: 'SSN571' or 'W613').
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString StartingBoatId = TEXT("SSN571");

	// Sea state (Beaufort 0-6) picked on the title screen; seeds UOceanManager at patrol start.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 MenuSeaState = 3;

	// Begin a new campaign for a side (USA/USSR) in a starting boat.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void StartNewCampaign(FString Side, FString InStartingBoatId);

	// Load a campaign from a save slot.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void LoadCampaign(FString SaveSlot);

	// Write the current campaign to the active save slot.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SaveCampaign();

};
