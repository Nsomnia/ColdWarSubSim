// ADeckGunActor — Deck gun: surfaced gun action for diesel boats only.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  A deck gun for surfaced action against small craft — on diesel boats (GUPPY/Tang) only. Nautilus never had one and this actor is never attached to her. Firing surfaced, in daylight, against anything with a gun of its own is a good way to lose a submarine.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DeckGunActor.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ADeckGunActor : public AActor
{
	GENERATED_BODY()

public:
	ADeckGunActor();

	// Gun calibre in millimetres.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float CalibreMm = 0.0f;

	// Rounds remaining.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 AmmoRemaining = 0;

	// Fire one round at a target.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void FireAt(FVector Target);

	// True when manned, loaded and surfaced.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool CanFire();

};
