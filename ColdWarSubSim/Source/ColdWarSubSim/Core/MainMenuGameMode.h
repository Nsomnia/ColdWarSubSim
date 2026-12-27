// AMainMenuGameMode — Game mode for the title screen.
// (New for M1 — NOT yet compiled or run on UE 5.9.
//  Sets AMainMenuHUD as the HUD and spawns no pawn: the title screen is drawn entirely on the canvas.)
#pragma once

#include "CoreMinimal.h"
#include "Core/ColdWarGameMode.h"
#include "MainMenuGameMode.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AMainMenuGameMode : public AColdWarGameMode
{
	GENERATED_BODY()

public:
	AMainMenuGameMode();
};
