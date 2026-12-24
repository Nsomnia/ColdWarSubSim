// UTorpedoTubeComponent — Torpedo tube: load, flood, equalise, fire, reload.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  One tube: its state (empty / loaded / flooded / fired), its weapon, and its reload timer. Nautilus has six bow tubes and no stern tubes. Reload is a crew action with a real duration — the torpedo officer's active ability shortens it.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TorpedoTubeComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UTorpedoTubeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTorpedoTubeComponent();

	// Tube number (1-6 on Nautilus).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 TubeNumber = 0;

	// Weapon currently in the tube (empty if blank).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString LoadedWeaponId;

	// Seconds left on the current reload.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float ReloadTimeRemaining = 0.0f;

	// Begin loading a weapon.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Load(FString WeaponId);

	// Flood the tube (pre-fire).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void FloodTube();

	// Fire the tube; false if not ready.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool Fire();

};
