// USonarAudioComponent — stub implementation (skeleton, UE 5.8).
#include "Audio/SonarAudioComponent.h"

USonarAudioComponent::USonarAudioComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USonarAudioComponent::SetContactAudio(int32 ContactId, float Bearing, float Strength)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: USonarAudioComponent::SetContactAudio not implemented."));
}

void USonarAudioComponent::PlayTorpedoWarning()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: USonarAudioComponent::PlayTorpedoWarning not implemented."));
}
