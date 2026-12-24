// ARadioStation — Radio room: HQ traffic, transmission, VLF.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Receive HQ traffic and transmit — transmission exposes the boat. Underwater there is no HQ contact; surfaced, snorkelling or with a towed antenna out, contact reports arrive (see Docs/01-Story-Campaign.md). Masts: VLF loop, BRD-6B, BRA-19, BRA-9 (Nautilus fit).
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "RadioStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ARadioStation : public AStationBase
{
	GENERATED_BODY()

public:
	ARadioStation();

	// True when a towed antenna is out (receives, and can be seen).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bAntennaDeployed = false;

	// Transmit (exposes the boat's approximate position).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void TransmitReport(FString Message);

	// Read queued HQ messages; returns the count.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	int32 ReadMessages();

};
