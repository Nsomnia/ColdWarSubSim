// ANautilusPawn — USS Nautilus (SSN-571): the player's first nuclear command.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Nautilus as a pawn: S2W reactor plant, two shafts, 13,400 hp, six bow torpedo tubes and no deck gun (see Docs/04-Ships-Submarines.md for the canonical data). Nuclear propulsion means no snorkelling and no battery charging — the reactor system is the boat's heart instead. All Nautilus-specific behaviour lives here; generic boat behaviour stays in ASubmarinePawn.
#pragma once

#include "CoreMinimal.h"
#include "Submarine/SubmarinePawn.h"
#include "NautilusPawn.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ANautilusPawn : public ASubmarinePawn
{
	GENERATED_BODY()

public:
	ANautilusPawn();

	// Current reactor power output, 0-100%.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float ReactorPowerPercent = 0.0f;

	// Bow torpedo tubes (6 on Nautilus).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	int32 TorpedoTubesBow = 0;

	// Emergency reactor shutdown (SCRAM).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void ScramReactor();

	// False for Nautilus — nuclear boats do not snorkel.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool CanSnorkel();

};
