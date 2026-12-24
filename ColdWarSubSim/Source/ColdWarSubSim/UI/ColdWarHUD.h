// AColdWarHUD — HUD: minimal, diegetic-first overlay (depth, speed, time, alerts).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The HUD is deliberately thin: depth, speed, course, campaign time and compression, and alerts. Instruments live in the world (gauges, dials, plotter); the chart table and station screens are widgets. The HUD never replaces a station — it tells the player where to look.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ColdWarHUD.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AColdWarHUD : public AHUD
{
	GENERATED_BODY()

public:
	AColdWarHUD();

	// Debug overlay toggle (off in normal play).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bShowColdWarDebugInfo = false;

	// Flash an alert (contact, detection, damage).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ShowAlert(FString Message);

	// Update the compression indicator.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetTimeCompressionDisplay(float Rate);

};
