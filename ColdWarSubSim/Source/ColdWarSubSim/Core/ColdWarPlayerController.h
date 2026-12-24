// AColdWarPlayerController — Player controller: first-person movement, station interaction, input.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The player's hands. Handles first-person walking inside the boat (and on the docks), interacting with stations (E), helm/plane axes, periscope control, and time-compression keys. The camera is a first-person camera; there is no third-person camera in the design except as a debug toggle.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ColdWarPlayerController.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AColdWarPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AColdWarPlayerController();

	// First-person walk speed in cm/s.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float WalkSpeed = 0.0f;

	// Station the player is currently looking at / using (null if none).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	class AStationBase* FocusedStation;

	// Use the focused station, or leave it if already using it.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void InteractWithStation();

	// Request a time-compression level (clamped by context).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetTimeCompression(float NewRate);

	// True pause via SetGamePaused (see Docs/06-Time-Compression.md).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void TogglePause();

};
