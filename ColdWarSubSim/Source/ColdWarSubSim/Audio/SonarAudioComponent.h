// USonarAudioComponent — Sonar audio: the hydrophone feed as a gameplay channel.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Turn it up and listen. Bearing, tonals, cavitation, the whine of an incoming torpedo — the hydrophone feed is a real gameplay channel, mixed from the detection model's contact data. Headphones recommended, and the game says so (see Docs/07-Audio-Visual.md).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SonarAudioComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API USonarAudioComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USonarAudioComponent();

	// Hydrophone volume 0-1.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float Volume = 0.0f;

	// Headphone mix (binaural bearings) on/off.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bHeadphonesMode = false;

	// Feed one contact's audio (tonals + bearing).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetContactAudio(int32 ContactId, float Bearing, float Strength);

	// The sound no submariner wants to hear.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void PlayTorpedoWarning();

};
