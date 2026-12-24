// UGameTimeSubsystem — Campaign clock: a double seconds-since-epoch + transit mode.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The game's second clock (see Docs/06-Time-Compression.md). Owns the campaign time as a double, the compression level, and transit mode: at 32x-4096x the game advances by analytic dead reckoning with coarse event checks instead of per-frame physics. `SetGlobalTimeDilation` is used only in the 0.25x-4x band and never for voyages. Pause is SetGamePaused, never dilation 0.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameTimeSubsystem.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UGameTimeSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UGameTimeSubsystem();

	// Seconds since the campaign epoch (1 Jan 1954).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	double CampaignSeconds = 0.0;

	// Current compression: 1, 2, 4, 8, 32, 128, 512, 1024 or 4096.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float CompressionRate = 0.0f;

	// True when running dead-reckoning transit instead of physics.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bInTransitMode = false;

	// Request a compression level (clamped by context — no 4096x in combat).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetCompression(float NewRate);

	// Suspend physics; advance by dead reckoning + event checks.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void EnterTransitMode();

	// Rebuild the local frame at the new position; resume physics.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ExitTransitMode();

	// Campaign date/time as '8 Mar 1961, 13:00'.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FString GetDateTimeString();

};
