// AMainMenuGameMode — Game mode for the title screen.
// (New for M1 — NOT yet compiled or run on UE 5.9.
//  Inherits the patrol rules from AColdWarGameMode and swaps in the title-screen HUD,
//  the cold-war player controller and no default pawn. Set as GlobalDefaultGameMode in
//  Config/DefaultEngine.ini so the MainMenu map (or an empty template map) opens onto it.)
#include "MainMenuGameMode.h"
#include "Core/ColdWarPlayerController.h"
#include "UI/MainMenuHUD.h"

AMainMenuGameMode::AMainMenuGameMode()
{
	HUDClass = AMainMenuHUD::StaticClass();
	PlayerControllerClass = AColdWarPlayerController::StaticClass();
	DefaultPawnClass = nullptr;
}
