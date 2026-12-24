// UColdWarSaveGame — Save game: campaign, crew, log, diary, difficulty, boat state.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Everything that must survive a session: campaign side and date, boat and loadout, crew roster with skills/morale/rank, upgrade points, the automatic captain's log, the player-written diary, and the difficulty toggles. Saved per patrol in port and on demand.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ColdWarSaveGame.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UColdWarSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UColdWarSaveGame();

	// 'USA' or 'USSR'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString CampaignSide;

	// Campaign clock at save time.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double CampaignSeconds = 0.0;

	// Unspent upgrade points.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 UpgradePoints = 0;

	// Automatic log entries (newest last).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	TArray<FString> CaptainsLog;

	// Player-written diary entries.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	TArray<FString> DiaryEntries;

	// Append an automatic log entry with date/time/position stamp.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void AddLogEntry(FString Entry);

	// Append a player-written diary entry.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void AddDiaryEntry(FString Entry);

};
