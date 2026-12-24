// ASonarStation — Sonar station: passive/active sonar, tracking, towed array.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The boat's ears and the game's second screen. Passive broadband and narrowband, active ping (and its consequences), target tracking and TMA, towed array when fitted. A contact is a line on a waterfall that gets stronger — classification comes from tonals and behaviour, and can be wrong. The sonar officer's skill sets how much the player is told.
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "SonarStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ASonarStation : public AStationBase
{
	GENERATED_BODY()

public:
	ASonarStation();

	// True while actively pinging (reveals the boat).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bActivePinging = false;

	// Contacts currently tracked from this station.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 TrackedContacts = 0;

	// Emit an active ping (finds them, reveals you).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void PingActive();

	// Begin tracking a contact for TMA.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void StartTracking(int32 ContactId);

	// Bearing to a tracked contact.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetContactBearing(int32 ContactId);

};
