// AMainMenuHUD — Title screen drawn entirely on the HUD canvas: animated North Atlantic, pixel-font menus.
// (New for M1 — NOT yet compiled or run on UE 5.9. No widget, texture or font assets required:
//  every pixel is procedural. A night sea horizon with swell lines, a surfaced Nautilus silhouette
//  with wake and sonar pings, a drifting patrol aircraft, moon, stars, cloud bands, film grain and
//  letterbox bars; text uses an embedded 5x7 bitmap font drawn with DrawRect. Screens:
//  0 = Main, 1 = Settings, 2 = Credits. Input is polled each frame from APlayerController:
//  Up/Down or W/S move, Enter/Space select, Left/Right or A/D change a setting, Escape back,
//  mouse hover and left click. Choices (side, sea state) live in UColdWarGameInstance.)
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MainMenuHUD.generated.h"

// One twinkling star on the night-sky backdrop (U/V are 0-1 screen fractions).
struct FColdWarMenuStar
{
	float U = 0.0f;
	float V = 0.0f;
	float Phase = 0.0f;
	float Speed = 0.0f;
	float Size = 1.0f;
};

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AMainMenuHUD : public AHUD
{
	GENERATED_BODY()

public:
	AMainMenuHUD();

	virtual void BeginPlay() override;
	virtual void DrawHUD() override;

	// CRT scanline and film grain overlay (toggle in Settings).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	bool bShowFilmGrain = true;

	// Every string drawn this frame, one per line — for automation probes.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim")
	FString Written;

	// Current screen: 0 = Main, 1 = Settings, 2 = Credits.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim")
	int32 CurrentScreen = 0;

	// Highlighted menu row.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ColdWarSubSim")
	int32 SelectedIndex = 0;

private:
	int32 GetItemCount() const;
	float GetRowStartY(float H) const;
	float GetRowHeight(float H) const;
	float SnapPixel(float Pixel) const;
	float PixelTextWidth(const FString& Text, float Pixel) const;

	void UpdateInput(float W, float H, float MouseX, float MouseY, bool bMouseValid);
	void ActivateMainItem(int32 Index);
	void ActivateSettingsItem(int32 Index);
	void CycleSetting(int32 Index, int32 Direction);
	void SetStatus(const FString& Message);

	void DrawPixelText(const FString& Text, float X, float Y, float Pixel, FLinearColor Color);
	void DrawGradient(float X, float Y, float Width, float Height, const FLinearColor& Top, const FLinearColor& Bottom, int32 Bands);
	void DrawCircleOutline(float CX, float CY, float Radius, FLinearColor Color, float Thickness, int32 Segments);
	void DrawCircleFilled(float CX, float CY, float Radius, FLinearColor Color);
	void DrawBackdrop(float W, float H, float Time, int32 SeaState);
	void DrawNautilus(float X, float WaterY, float Length, float Time, int32 SeaState);
	void DrawFrameOverlay(float W, float H, float U, float Time);
	void DrawMenuScreen(float W, float H, float U, float Time, const FLinearColor& Accent, bool bSoviet);
	void DrawSettingsScreen(float W, float H, float U, float Time, const FLinearColor& Accent, bool bSoviet, int32 SeaState);
	void DrawCreditsScreen(float W, float H, float U, const FLinearColor& Accent);

	TArray<FColdWarMenuStar> Stars;
	FString StatusMessage;
	float StatusMessageUntil = 0.0f;
	float Now = 0.0f;
	float LastMouseX = -100000.0f;
	float LastMouseY = -100000.0f;
	bool bInputModeSet = false;
};
