// AMainMenuHUD — procedural title screen (see header for the design note).
// (New for M1 — NOT yet compiled or run on UE 5.9. Everything is drawn with AHUD::DrawRect and
//  AHUD::DrawLine in the HUD canvas space; colours are linear, as AHUD tints are linear.)
#include "MainMenuHUD.h"
#include "Core/ColdWarGameInstance.h"
#include "Engine/Canvas.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/Char.h"
#include "Misc/Paths.h"

namespace
{
	// 5x7 bitmap font: each row is 5 characters, '1' lights a pixel. Upper case only;
	// text is upper-cased before lookup, unknown characters draw as blanks.
	struct FMenuGlyph
	{
		TCHAR Char;
		const TCHAR* Rows[7];
	};

	const FMenuGlyph GMenuGlyphs[] =
	{
		{ 'A', { TEXT("01110"), TEXT("10001"), TEXT("10001"), TEXT("11111"), TEXT("10001"), TEXT("10001"), TEXT("10001") } },
		{ 'B', { TEXT("11110"), TEXT("10001"), TEXT("10001"), TEXT("11110"), TEXT("10001"), TEXT("10001"), TEXT("11110") } },
		{ 'C', { TEXT("01110"), TEXT("10001"), TEXT("10000"), TEXT("10000"), TEXT("10000"), TEXT("10001"), TEXT("01110") } },
		{ 'D', { TEXT("11110"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("11110") } },
		{ 'E', { TEXT("11111"), TEXT("10000"), TEXT("10000"), TEXT("11110"), TEXT("10000"), TEXT("10000"), TEXT("11111") } },
		{ 'F', { TEXT("11111"), TEXT("10000"), TEXT("10000"), TEXT("11110"), TEXT("10000"), TEXT("10000"), TEXT("10000") } },
		{ 'G', { TEXT("01110"), TEXT("10001"), TEXT("10000"), TEXT("10111"), TEXT("10001"), TEXT("10001"), TEXT("01111") } },
		{ 'H', { TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("11111"), TEXT("10001"), TEXT("10001"), TEXT("10001") } },
		{ 'I', { TEXT("11111"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("11111") } },
		{ 'J', { TEXT("00111"), TEXT("00010"), TEXT("00010"), TEXT("00010"), TEXT("00010"), TEXT("10010"), TEXT("01100") } },
		{ 'K', { TEXT("10001"), TEXT("10010"), TEXT("10100"), TEXT("11000"), TEXT("10100"), TEXT("10010"), TEXT("10001") } },
		{ 'L', { TEXT("10000"), TEXT("10000"), TEXT("10000"), TEXT("10000"), TEXT("10000"), TEXT("10000"), TEXT("11111") } },
		{ 'M', { TEXT("10001"), TEXT("11011"), TEXT("10101"), TEXT("10101"), TEXT("10001"), TEXT("10001"), TEXT("10001") } },
		{ 'N', { TEXT("10001"), TEXT("11001"), TEXT("10101"), TEXT("10011"), TEXT("10001"), TEXT("10001"), TEXT("10001") } },
		{ 'O', { TEXT("01110"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("01110") } },
		{ 'P', { TEXT("11110"), TEXT("10001"), TEXT("10001"), TEXT("11110"), TEXT("10000"), TEXT("10000"), TEXT("10000") } },
		{ 'Q', { TEXT("01110"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10101"), TEXT("10010"), TEXT("01101") } },
		{ 'R', { TEXT("11110"), TEXT("10001"), TEXT("10001"), TEXT("11110"), TEXT("10100"), TEXT("10010"), TEXT("10001") } },
		{ 'S', { TEXT("01111"), TEXT("10000"), TEXT("10000"), TEXT("01110"), TEXT("00001"), TEXT("00001"), TEXT("11110") } },
		{ 'T', { TEXT("11111"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100") } },
		{ 'U', { TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("01110") } },
		{ 'V', { TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("01010"), TEXT("00100") } },
		{ 'W', { TEXT("10001"), TEXT("10001"), TEXT("10001"), TEXT("10101"), TEXT("10101"), TEXT("10101"), TEXT("01010") } },
		{ 'X', { TEXT("10001"), TEXT("10001"), TEXT("01010"), TEXT("00100"), TEXT("01010"), TEXT("10001"), TEXT("10001") } },
		{ 'Y', { TEXT("10001"), TEXT("10001"), TEXT("01010"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100") } },
		{ 'Z', { TEXT("11111"), TEXT("00001"), TEXT("00010"), TEXT("00100"), TEXT("01000"), TEXT("10000"), TEXT("11111") } },
		{ '0', { TEXT("01110"), TEXT("10001"), TEXT("10011"), TEXT("10101"), TEXT("11001"), TEXT("10001"), TEXT("01110") } },
		{ '1', { TEXT("00100"), TEXT("01100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("01110") } },
		{ '2', { TEXT("01110"), TEXT("10001"), TEXT("00001"), TEXT("00010"), TEXT("00100"), TEXT("01000"), TEXT("11111") } },
		{ '3', { TEXT("11110"), TEXT("00001"), TEXT("00001"), TEXT("01110"), TEXT("00001"), TEXT("00001"), TEXT("11110") } },
		{ '4', { TEXT("00010"), TEXT("00110"), TEXT("01010"), TEXT("10010"), TEXT("11111"), TEXT("00010"), TEXT("00010") } },
		{ '5', { TEXT("11111"), TEXT("10000"), TEXT("11110"), TEXT("00001"), TEXT("00001"), TEXT("10001"), TEXT("01110") } },
		{ '6', { TEXT("00110"), TEXT("01000"), TEXT("10000"), TEXT("11110"), TEXT("10001"), TEXT("10001"), TEXT("01110") } },
		{ '7', { TEXT("11111"), TEXT("00001"), TEXT("00010"), TEXT("00100"), TEXT("01000"), TEXT("01000"), TEXT("01000") } },
		{ '8', { TEXT("01110"), TEXT("10001"), TEXT("10001"), TEXT("01110"), TEXT("10001"), TEXT("10001"), TEXT("01110") } },
		{ '9', { TEXT("01110"), TEXT("10001"), TEXT("10001"), TEXT("01111"), TEXT("00001"), TEXT("00010"), TEXT("01100") } },
		{ ' ', { TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000") } },
		{ '.', { TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00100") } },
		{ '-', { TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("11111"), TEXT("00000"), TEXT("00000"), TEXT("00000") } },
		{ ':', { TEXT("00000"), TEXT("00100"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00100"), TEXT("00000") } },
		{ '/', { TEXT("00001"), TEXT("00001"), TEXT("00010"), TEXT("00100"), TEXT("01000"), TEXT("10000"), TEXT("10000") } },
		{ '>', { TEXT("10000"), TEXT("01000"), TEXT("00100"), TEXT("00010"), TEXT("00100"), TEXT("01000"), TEXT("10000") } },
		{ '<', { TEXT("00001"), TEXT("00010"), TEXT("00100"), TEXT("01000"), TEXT("00100"), TEXT("00010"), TEXT("00001") } },
		{ '&', { TEXT("01100"), TEXT("10010"), TEXT("10100"), TEXT("01000"), TEXT("10101"), TEXT("10010"), TEXT("01101") } },
		{ '!', { TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("00000"), TEXT("00100") } },
		{ '?', { TEXT("01110"), TEXT("10001"), TEXT("00001"), TEXT("00010"), TEXT("00100"), TEXT("00000"), TEXT("00100") } },
		{ ',', { TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00000"), TEXT("00100"), TEXT("01000") } },
		{ '(', { TEXT("00010"), TEXT("00100"), TEXT("01000"), TEXT("01000"), TEXT("01000"), TEXT("00100"), TEXT("00010") } },
		{ ')', { TEXT("01000"), TEXT("00100"), TEXT("00010"), TEXT("00010"), TEXT("00010"), TEXT("00100"), TEXT("01000") } },
		{ '+', { TEXT("00000"), TEXT("00100"), TEXT("00100"), TEXT("11111"), TEXT("00100"), TEXT("00100"), TEXT("00000") } },
		{ '=', { TEXT("00000"), TEXT("00000"), TEXT("11111"), TEXT("00000"), TEXT("11111"), TEXT("00000"), TEXT("00000") } },
		{ '%', { TEXT("11001"), TEXT("11010"), TEXT("00100"), TEXT("00100"), TEXT("00100"), TEXT("01011"), TEXT("10011") } }
	};

	const FMenuGlyph* FindGlyph(TCHAR Ch)
	{
		for (const FMenuGlyph& Glyph : GMenuGlyphs)
		{
			if (Glyph.Char == Ch)
			{
				return &Glyph;
			}
		}
		return nullptr;
	}

	const TCHAR* GMainItems[5] = { TEXT("NEW CAMPAIGN"), TEXT("CONTINUE"), TEXT("SETTINGS"), TEXT("CREDITS"), TEXT("QUIT") };
	const TCHAR* GSettingLabels[4] = { TEXT("SIDE"), TEXT("SEA STATE"), TEXT("CRT FILTER"), TEXT("BACK") };
	const TCHAR* GCreditLines[6] =
	{
		TEXT("A COLD WAR SUBMARINE SIMULATOR  1954 - 1962"),
		TEXT("DESIGN AND CODE  DEREK / TEK GAME STUDIO"),
		TEXT("ENGINE  UNREAL ENGINE 5.9"),
		TEXT("STARRING  USS NAUTILUS SSN-571"),
		TEXT("M1 PRE-ALPHA  TITLE SCREEN  NO MAPS YET"),
		TEXT("MIT LICENSE  SEE LICENSE FILE")
	};
}

AMainMenuHUD::AMainMenuHUD()
{
	PrimaryActorTick.bCanEverTick = true;
	bShowFilmGrain = true;
}

void AMainMenuHUD::BeginPlay()
{
	Super::BeginPlay();

	// Deterministic star field so every launch of the title screen is the same night sky.
	Stars.Reset();
	FRandomStream Stream(1954);
	const int32 StarCount = 110;
	for (int32 i = 0; i < StarCount; ++i)
	{
		FColdWarMenuStar Star;
		Star.U = Stream.FRand();
		Star.V = Stream.FRand();
		Star.Phase = Stream.FRand() * 6.2831853f;
		Star.Speed = 0.4f + Stream.FRand() * 1.8f;
		Star.Size = 1.0f + Stream.FRand() * 1.6f;
		Stars.Add(Star);
	}
}

void AMainMenuHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas)
	{
		return;
	}

	if (PlayerOwner && !bInputModeSet)
	{
		PlayerOwner->SetShowMouseCursor(true);
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		PlayerOwner->SetInputMode(InputMode);
		bInputModeSet = true;
	}

	const float W = static_cast<float>(Canvas->ClipX);
	const float H = static_cast<float>(Canvas->ClipY);
	if (W < 32.0f || H < 32.0f)
	{
		return;
	}
	const float U = H / 1080.0f;
	Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;

	float MouseX = 0.0f;
	float MouseY = 0.0f;
	const bool bMouseValid = PlayerOwner && PlayerOwner->GetMousePosition(MouseX, MouseY);

	UpdateInput(W, H, MouseX, MouseY, bMouseValid);

	UColdWarGameInstance* GameInstance = GetWorld() ? Cast<UColdWarGameInstance>(GetWorld()->GetGameInstance()) : nullptr;
	const bool bSoviet = GameInstance && GameInstance->CampaignSide == TEXT("USSR");
	const int32 SeaState = GameInstance ? GameInstance->MenuSeaState : 3;
	const FLinearColor Accent = bSoviet
		? FLinearColor(0.90f, 0.26f, 0.20f, 1.0f)
		: FLinearColor(0.93f, 0.70f, 0.32f, 1.0f);

	Written.Reset();

	DrawBackdrop(W, H, Now, SeaState);
	DrawFrameOverlay(W, H, U, Now);

	if (CurrentScreen == 0)
	{
		DrawMenuScreen(W, H, U, Now, Accent, bSoviet);
	}
	else if (CurrentScreen == 1)
	{
		DrawSettingsScreen(W, H, U, Now, Accent, bSoviet, SeaState);
	}
	else
	{
		DrawCreditsScreen(W, H, U, Accent);
	}

	if (Now < StatusMessageUntil && !StatusMessage.IsEmpty())
	{
		DrawPixelText(StatusMessage, W * 0.075f, H * 0.862f, SnapPixel(2.7f * U), FLinearColor(0.95f, 0.42f, 0.34f, 1.0f));
	}
}

int32 AMainMenuHUD::GetItemCount() const
{
	if (CurrentScreen == 0)
	{
		return 5;
	}
	if (CurrentScreen == 1)
	{
		return 4;
	}
	return 1;
}

float AMainMenuHUD::GetRowStartY(float H) const
{
	if (CurrentScreen == 0)
	{
		return H * 0.50f;
	}
	if (CurrentScreen == 1)
	{
		return H * 0.44f;
	}
	return H * 0.86f;
}

float AMainMenuHUD::GetRowHeight(float H) const
{
	return CurrentScreen == 0 ? H * 0.058f : H * 0.072f;
}

float AMainMenuHUD::SnapPixel(float Pixel) const
{
	return FMath::Max(1.0f, FMath::RoundToFloat(Pixel * 2.0f) * 0.5f);
}

float AMainMenuHUD::PixelTextWidth(const FString& Text, float Pixel) const
{
	if (Text.IsEmpty())
	{
		return 0.0f;
	}
	return Text.Len() * 6.0f * Pixel - Pixel;
}

void AMainMenuHUD::SetStatus(const FString& Message)
{
	StatusMessage = Message;
	StatusMessageUntil = Now + 4.5f;
}

void AMainMenuHUD::UpdateInput(float W, float H, float MouseX, float MouseY, bool bMouseValid)
{
	APlayerController* PC = PlayerOwner;
	if (!PC)
	{
		return;
	}

	const bool bUp = PC->WasInputKeyJustPressed(EKeys::Up) || PC->WasInputKeyJustPressed(EKeys::W);
	const bool bDown = PC->WasInputKeyJustPressed(EKeys::Down) || PC->WasInputKeyJustPressed(EKeys::S);
	const bool bLeft = PC->WasInputKeyJustPressed(EKeys::Left) || PC->WasInputKeyJustPressed(EKeys::A);
	const bool bRight = PC->WasInputKeyJustPressed(EKeys::Right) || PC->WasInputKeyJustPressed(EKeys::D);
	const bool bConfirm = PC->WasInputKeyJustPressed(EKeys::Enter) || PC->WasInputKeyJustPressed(EKeys::SpaceBar);
	const bool bBack = PC->WasInputKeyJustPressed(EKeys::Escape);
	const bool bClick = PC->WasInputKeyJustPressed(EKeys::LeftMouseButton);

	if (CurrentScreen == 2)
	{
		if (bConfirm || bBack || bClick)
		{
			CurrentScreen = 0;
			SelectedIndex = 0;
		}
		return;
	}

	const int32 ItemCount = GetItemCount();
	int32 HoverIndex = INDEX_NONE;
	if (bMouseValid)
	{
		const float RowY0 = GetRowStartY(H);
		const float RowH = GetRowHeight(H);
		const float Left = W * 0.075f;
		const float Right = W * 0.75f;
		for (int32 i = 0; i < ItemCount; ++i)
		{
			const float Top = RowY0 + i * RowH - RowH * 0.12f;
			if (MouseX >= Left && MouseX <= Right && MouseY >= Top && MouseY <= Top + RowH * 1.08f)
			{
				HoverIndex = i;
				break;
			}
		}
		const bool bMoved = FMath::Abs(MouseX - LastMouseX) > 0.5f || FMath::Abs(MouseY - LastMouseY) > 0.5f;
		LastMouseX = MouseX;
		LastMouseY = MouseY;
		if (bMoved && HoverIndex != INDEX_NONE)
		{
			SelectedIndex = HoverIndex;
		}
	}

	if (bUp)
	{
		SelectedIndex = (SelectedIndex + ItemCount - 1) % ItemCount;
	}
	if (bDown)
	{
		SelectedIndex = (SelectedIndex + 1) % ItemCount;
	}

	const int32 ClickedIndex = (bClick && HoverIndex != INDEX_NONE) ? HoverIndex : INDEX_NONE;

	if (CurrentScreen == 0)
	{
		if (bConfirm)
		{
			ActivateMainItem(SelectedIndex);
		}
		else if (ClickedIndex != INDEX_NONE)
		{
			ActivateMainItem(ClickedIndex);
		}
	}
	else if (CurrentScreen == 1)
	{
		if (bLeft)
		{
			CycleSetting(SelectedIndex, -1);
		}
		if (bRight)
		{
			CycleSetting(SelectedIndex, 1);
		}
		if (bConfirm)
		{
			ActivateSettingsItem(SelectedIndex);
		}
		else if (ClickedIndex != INDEX_NONE)
		{
			ActivateSettingsItem(ClickedIndex);
		}
	}

	if (bBack && CurrentScreen != 0)
	{
		CurrentScreen = 0;
		SelectedIndex = 0;
	}
}

void AMainMenuHUD::ActivateMainItem(int32 Index)
{
	UColdWarGameInstance* GameInstance = GetWorld() ? Cast<UColdWarGameInstance>(GetWorld()->GetGameInstance()) : nullptr;

	switch (Index)
	{
	case 0: // NEW CAMPAIGN
	{
		const FString Side = GameInstance ? GameInstance->CampaignSide : FString(TEXT("USA"));
		const FString Boat = GameInstance ? GameInstance->StartingBoatId : FString(TEXT("SSN571"));
		if (GameInstance)
		{
			GameInstance->StartNewCampaign(Side, Boat);
		}
		const FString HarbourMapFile = FPaths::ProjectContentDir() + TEXT("Maps/GrotonHarbour.umap");
		if (FPaths::FileExists(HarbourMapFile))
		{
			UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/Maps/GrotonHarbour")));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("AMainMenuHUD: %s is missing - run Tools/EditorPython/GenerateProject.py first."), *HarbourMapFile);
			SetStatus(TEXT("HARBOUR MAP NOT BUILT - RUN TOOLS/EDITORPYTHON/GENERATEPROJECT.PY"));
		}
		break;
	}
	case 1: // CONTINUE
		SetStatus(TEXT("NO SAVE SLOT YET - START A NEW CAMPAIGN"));
		break;
	case 2: // SETTINGS
		CurrentScreen = 1;
		SelectedIndex = 0;
		break;
	case 3: // CREDITS
		CurrentScreen = 2;
		SelectedIndex = 0;
		break;
	case 4: // QUIT
		UKismetSystemLibrary::QuitGame(this, PlayerOwner, EQuitPreference::Quit, false);
		break;
	default:
		break;
	}
}

void AMainMenuHUD::ActivateSettingsItem(int32 Index)
{
	if (Index == 3)
	{
		CurrentScreen = 0;
		SelectedIndex = 0;
	}
	else
	{
		CycleSetting(Index, 1);
	}
}

void AMainMenuHUD::CycleSetting(int32 Index, int32 Direction)
{
	UColdWarGameInstance* GameInstance = GetWorld() ? Cast<UColdWarGameInstance>(GetWorld()->GetGameInstance()) : nullptr;

	switch (Index)
	{
	case 0: // SIDE
		if (GameInstance)
		{
			const bool bWasSoviet = GameInstance->CampaignSide == TEXT("USSR");
			const bool bSoviet = Direction != 0 ? !bWasSoviet : bWasSoviet;
			GameInstance->CampaignSide = bSoviet ? TEXT("USSR") : TEXT("USA");
			GameInstance->StartingBoatId = bSoviet ? TEXT("W613") : TEXT("SSN571");
		}
		break;
	case 1: // SEA STATE
		if (GameInstance)
		{
			GameInstance->MenuSeaState = FMath::Clamp(GameInstance->MenuSeaState + Direction, 0, 6);
		}
		break;
	case 2: // CRT FILTER
		bShowFilmGrain = !bShowFilmGrain;
		break;
	default:
		break;
	}
}

void AMainMenuHUD::DrawPixelText(const FString& Text, float X, float Y, float Pixel, FLinearColor Color)
{
	if (!Written.IsEmpty())
	{
		Written += TEXT("\n");
	}
	Written += Text;

	const float P = SnapPixel(Pixel);
	const int32 Len = Text.Len();
	for (int32 i = 0; i < Len; ++i)
	{
		const TCHAR Ch = FChar::ToUpper(Text[i]);
		const FMenuGlyph* Glyph = FindGlyph(Ch);
		if (!Glyph)
		{
			continue;
		}
		for (int32 Row = 0; Row < 7; ++Row)
		{
			const TCHAR* RowText = Glyph->Rows[Row];
			for (int32 Col = 0; Col < 5; ++Col)
			{
				if (RowText[Col] == '1')
				{
					DrawRect(Color, X + (i * 6 + Col) * P, Y + Row * P, P, P);
				}
			}
		}
	}
}

void AMainMenuHUD::DrawGradient(float X, float Y, float Width, float Height, const FLinearColor& Top, const FLinearColor& Bottom, int32 Bands)
{
	const int32 Count = FMath::Max(1, Bands);
	const float BandH = Height / Count;
	for (int32 i = 0; i < Count; ++i)
	{
		const float F = (i + 0.5f) / Count;
		const FLinearColor Band(
			Top.R + (Bottom.R - Top.R) * F,
			Top.G + (Bottom.G - Top.G) * F,
			Top.B + (Bottom.B - Top.B) * F,
			Top.A + (Bottom.A - Top.A) * F);
		DrawRect(Band, X, Y + i * BandH, Width, BandH + 1.0f);
	}
}

void AMainMenuHUD::DrawCircleOutline(float CX, float CY, float Radius, FLinearColor Color, float Thickness, int32 Segments)
{
	if (Radius <= 1.0f || Segments < 3)
	{
		return;
	}
	float PrevX = CX + Radius;
	float PrevY = CY;
	for (int32 i = 1; i <= Segments; ++i)
	{
		const float Angle = (2.0f * PI * i) / Segments;
		const float NX = CX + FMath::Cos(Angle) * Radius;
		const float NY = CY + FMath::Sin(Angle) * Radius;
		DrawLine(PrevX, PrevY, NX, NY, Color, Thickness);
		PrevX = NX;
		PrevY = NY;
	}
}

void AMainMenuHUD::DrawCircleFilled(float CX, float CY, float Radius, FLinearColor Color)
{
	if (Radius <= 1.0f)
	{
		return;
	}
	const float Step = FMath::Max(1.0f, Radius * 0.035f);
	for (float DY = -Radius; DY <= Radius; DY += Step)
	{
		const float Half = FMath::Sqrt(FMath::Max(0.0f, Radius * Radius - DY * DY));
		DrawLine(CX - Half, CY + DY, CX + Half, CY + DY, Color, Step + 0.4f);
	}
}

void AMainMenuHUD::DrawBackdrop(float W, float H, float Time, int32 SeaState)
{
	const float U = H / 1080.0f;
	const float SeaNorm = FMath::Clamp(static_cast<float>(SeaState) / 6.0f, 0.0f, 1.0f);
	const float Horizon = H * 0.60f;

	// Night sky: near-black navy at the zenith to cold steel at the horizon.
	DrawGradient(0.0f, 0.0f, W, Horizon,
		FLinearColor(0.006f, 0.012f, 0.030f, 1.0f),
		FLinearColor(0.050f, 0.095f, 0.115f, 1.0f), 32);

	// Stars.
	for (const FColdWarMenuStar& Star : Stars)
	{
		const float Twinkle = 0.55f + 0.45f * FMath::Sin(Time * Star.Speed + Star.Phase);
		const float Alpha = Twinkle * (1.0f - Star.V * 0.72f) * 0.85f;
		DrawRect(FLinearColor(0.72f, 0.82f, 0.86f, Alpha), Star.U * W, Star.V * Horizon * 0.92f, Star.Size * U + 0.5f, Star.Size * U + 0.5f);
	}

	// Moon and its halo.
	const float MoonX = W * 0.755f;
	const float MoonY = H * 0.205f;
	const float MoonR = H * 0.040f;
	DrawCircleOutline(MoonX, MoonY, MoonR * 2.6f, FLinearColor(0.35f, 0.48f, 0.50f, 0.10f), 2.0f, 40);
	DrawCircleOutline(MoonX, MoonY, MoonR * 1.7f, FLinearColor(0.50f, 0.62f, 0.62f, 0.16f), 2.0f, 40);
	DrawCircleFilled(MoonX, MoonY, MoonR, FLinearColor(0.72f, 0.80f, 0.76f, 0.95f));

	// Slow cloud bands drifting across the sky and the moon.
	for (int32 i = 0; i < 5; ++i)
	{
		const float Speed = (6.0f + i * 2.5f) * U;
		const float BandW = W * (0.28f + 0.07f * i);
		const float BandX = FMath::Fmod(Time * Speed + i * W * 0.31f, W + BandW) - BandW;
		const float BandY = H * (0.06f + 0.055f * i);
		const float BandH = H * (0.012f + 0.004f * i);
		DrawRect(FLinearColor(0.015f, 0.025f, 0.035f, 0.32f), BandX, BandY, BandW, BandH);
	}

	// Region patrol aircraft: a slow silhouette crossing high in the sky, beacon blinking.
	{
		const float PlaneT = FMath::Fmod(Time, 52.0f) / 52.0f;
		const float PlaneX = W * (1.18f - 1.36f * PlaneT);
		const float PlaneY = H * 0.115f + FMath::Sin(Time * 0.21f) * H * 0.010f;
		const FLinearColor PlaneInk(0.012f, 0.020f, 0.028f, 0.90f);
		DrawRect(PlaneInk, PlaneX - 26.0f * U, PlaneY - 2.0f * U, 52.0f * U, 4.0f * U);
		DrawRect(PlaneInk, PlaneX - 4.0f * U, PlaneY - 14.0f * U, 8.0f * U, 28.0f * U);
		DrawRect(PlaneInk, PlaneX - 24.0f * U, PlaneY - 9.0f * U, 4.0f * U, 18.0f * U);
		if (FMath::Fmod(Time, 1.6f) < 0.16f)
		{
			DrawRect(FLinearColor(1.0f, 0.16f, 0.10f, 0.95f), PlaneX - 19.0f * U, PlaneY - 4.0f * U, 3.0f * U, 3.0f * U);
		}
	}

	// Sea.
	DrawGradient(0.0f, Horizon, W, H - Horizon,
		FLinearColor(0.035f, 0.075f, 0.085f, 1.0f),
		FLinearColor(0.004f, 0.009f, 0.014f, 1.0f), 40);

	// Moonlight path shimmering on the water.
	for (int32 i = 0; i < 26; ++i)
	{
		const float F = static_cast<float>(i) / 25.0f;
		const float RY = Horizon + F * (H - Horizon) * 0.82f;
		const float Sway = FMath::Sin(Time * 1.3f + i * 0.9f) * W * 0.010f * (0.3f + F);
		const float RW = MoonR * (0.7f + 2.6f * F) * (0.65f + 0.35f * FMath::Sin(Time * 1.7f + i * 1.7f));
		const float RA = FMath::Max(0.0f, (0.22f - 0.16f * F) * (0.5f + 0.5f * SeaNorm));
		DrawRect(FLinearColor(0.62f, 0.72f, 0.68f, RA), MoonX - RW + Sway, RY, RW * 2.0f, FMath::Max(1.0f, H * 0.0022f));
	}

	// Swell lines: far rows near the horizon are flat and dim, near rows are steep and bright.
	const int32 Rows = 22;
	const int32 Segments = 40;
	const float AmpScale = 0.45f + 1.05f * SeaNorm;
	for (int32 Row = 0; Row < Rows; ++Row)
	{
		const float F = static_cast<float>(Row) / (Rows - 1);
		const float BaseY = Horizon + F * F * (H - Horizon);
		const float Amp = H * (0.006f + 0.030f * F) * AmpScale;
		const float Freq = 16.0f * (0.85f - 0.55f * F);
		const float Speed = 0.35f + 1.5f * F;
		const float Thickness = 1.0f + 2.2f * F;
		const FLinearColor Col(0.16f + 0.22f * F, 0.36f + 0.30f * F, 0.42f + 0.26f * F, 0.14f + 0.32f * F);
		float PrevX = 0.0f;
		float PrevY = BaseY + FMath::Sin(Time * Speed + Row * 0.7f) * Amp;
		for (int32 S = 1; S <= Segments; ++S)
		{
			const float X = W * (static_cast<float>(S) / Segments);
			const float Phase = (static_cast<float>(S) / Segments) * (Freq * PI) + Time * Speed + Row * 0.7f;
			const float Y = BaseY + FMath::Sin(Phase) * Amp + FMath::Sin(Phase * 1.7f + Row) * Amp * 0.35f;
			DrawLine(PrevX, PrevY, X, Y, Col, Thickness);
			PrevX = X;
			PrevY = Y;
		}
	}

	// Nautilus gliding across the horizon, her sonar pinging into the night.
	const float BoatLen = W * 0.40f;
	const float CrossSpan = W + BoatLen * 2.0f;
	const float BoatX = FMath::Fmod(Time * W * 0.014f, CrossSpan) - BoatLen;
	DrawNautilus(BoatX, Horizon, BoatLen, Time, SeaState);

	const float PingT = FMath::Fmod(Time, 7.0f);
	const float PingLife = 4.5f;
	if (PingT < PingLife)
	{
		const float PingR = (PingT / PingLife) * W * 0.42f;
		const float PingA = (1.0f - PingT / PingLife) * 0.30f;
		const float SailCX = BoatX + BoatLen * 0.63f;
		const float SailCY = Horizon - BoatLen * 0.12f;
		DrawCircleOutline(SailCX, SailCY, PingR, FLinearColor(0.38f, 0.78f, 0.74f, PingA), 1.6f, 64);
	}
}

void AMainMenuHUD::DrawNautilus(float X, float WaterY, float Length, float Time, int32 SeaState)
{
	const float L = Length;
	const float HullH = L * 0.085f;
	const float SeaNorm = FMath::Clamp(static_cast<float>(SeaState) / 6.0f, 0.0f, 1.0f);
	const float BobAmp = HullH * (0.10f + 0.22f * SeaNorm);
	const float Bob = FMath::Sin(Time * 0.62f) * BobAmp + FMath::Sin(Time * 0.27f + 1.1f) * BobAmp * 0.5f;
	const float WY = WaterY + Bob;
	const FLinearColor Hull(0.005f, 0.010f, 0.016f, 1.0f);

	// Hull above the waterline: 64 vertical slices following an elliptical profile.
	const int32 Columns = 64;
	const float ColW = L / Columns;
	for (int32 i = 0; i < Columns; ++i)
	{
		const float U = (i + 0.5f) / Columns;
		const float T = U * 2.0f - 1.0f;
		const float Profile = FMath::Sqrt(FMath::Max(0.0f, 1.0f - T * T));
		const float BowFull = FMath::Lerp(1.0f, 0.86f, U);
		const float Top = HullH * Profile * BowFull * 0.46f;
		if (Top <= 0.35f)
		{
			continue;
		}
		const float Pitch = FMath::Sin(Time * 0.62f + 0.6f) * HullH * 0.05f * T;
		DrawRect(Hull, X + i * ColW, WY - Top + Pitch, ColW + 0.8f, Top + 1.0f);
	}

	// Deck casing.
	DrawRect(Hull, X + L * 0.05f, WY - HullH * 0.46f, L * 0.88f, HullH * 0.07f);

	// Sail, fairwater planes and periscopes.
	const float SailX = X + L * 0.585f;
	const float SailW = L * 0.085f;
	const float SailH = L * 0.21f;
	DrawRect(Hull, SailX, WY - SailH, SailW, SailH);
	DrawRect(Hull, SailX - SailW * 0.16f, WY - SailH, SailW * 1.32f, SailH * 0.14f);
	DrawRect(Hull, SailX + SailW * 0.28f, WY - SailH - L * 0.055f, SailW * 0.10f, L * 0.055f);
	DrawRect(Hull, SailX + SailW * 0.58f, WY - SailH - L * 0.038f, SailW * 0.09f, L * 0.038f);
	DrawRect(Hull, SailX + SailW * 0.50f, WY - SailH * 0.42f, SailW * 1.50f, SailH * 0.08f);

	// Bow wave.
	const float BowX = X + L * 0.985f;
	for (int32 i = 0; i < 4; ++i)
	{
		const float F = static_cast<float>(i) / 3.0f;
		const float WaveLen = L * (0.045f + 0.055f * F);
		const float WaveY = WY + HullH * (0.02f + 0.10f * F) + FMath::Sin(Time * 1.4f + i * 1.2f) * HullH * 0.05f;
		DrawLine(BowX - WaveLen, WaveY, BowX + L * 0.012f, WaveY, FLinearColor(0.62f, 0.78f, 0.80f, 0.55f - 0.10f * F), 1.6f + F);
	}

	// Wake trailing astern.
	for (int32 i = 0; i < 7; ++i)
	{
		const float F = static_cast<float>(i) / 6.0f;
		const float WakeLen = L * (0.16f + 0.42f * F);
		const float WakeY = WY + HullH * (0.10f + 0.34f * F) + FMath::Sin(Time * 0.9f + i) * HullH * 0.04f;
		const float WakeAlpha = 0.30f * (1.0f - F);
		DrawLine(X + L * 0.03f - WakeLen, WakeY, X + L * 0.035f, WakeY, FLinearColor(0.58f, 0.74f, 0.78f, WakeAlpha), 1.2f + 1.2f * (1.0f - F));
	}
}

void AMainMenuHUD::DrawFrameOverlay(float W, float H, float U, float Time)
{
	// Vignette: nested translucent edge strips.
	const int32 Slices = 14;
	const float Edge = FMath::Min(W, H) * 0.16f;
	for (int32 i = 0; i < Slices; ++i)
	{
		const float F = static_cast<float>(i) / Slices;
		const float Alpha = 0.05f * (1.0f - F) * (1.0f - F);
		const float Out = Edge * F;
		const float Thick = Edge / Slices + 1.0f;
		const FLinearColor Vignette(0.0f, 0.0f, 0.0f, Alpha);
		DrawRect(Vignette, 0.0f, Out, Thick, H - Out * 2.0f);
		DrawRect(Vignette, W - Out - Thick, Out, Thick, H - Out * 2.0f);
		DrawRect(Vignette, Out, 0.0f, W - Out * 2.0f, Thick);
		DrawRect(Vignette, Out, H - Out - Thick, W - Out * 2.0f, Thick);
	}

	// Letterbox bars.
	const float BarH = H * 0.07f;
	DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 1.0f), 0.0f, 0.0f, W, BarH);
	DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 1.0f), 0.0f, H - BarH, W, BarH);
	DrawRect(FLinearColor(0.35f, 0.45f, 0.45f, 0.35f), 0.0f, BarH - 1.0f, W, 1.0f);
	DrawRect(FLinearColor(0.35f, 0.45f, 0.45f, 0.35f), 0.0f, H - BarH, W, 1.0f);

	if (bShowFilmGrain)
	{
		// CRT scanlines.
		const float Step = FMath::Max(2.5f, 3.0f * U);
		for (float Y = 0.0f; Y < H; Y += Step)
		{
			DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.10f), 0.0f, Y, W, 1.0f);
		}

		// Frame-hashed grain speckle (24 fps cadence).
		const int32 Frame = FMath::FloorToInt(Time * 24.0f);
		FRandomStream Grain(Frame * 7919 + 17);
		for (int32 i = 0; i < 90; ++i)
		{
			const float GX = Grain.FRand() * W;
			const float GY = Grain.FRand() * H;
			const float GA = 0.03f + Grain.FRand() * 0.07f;
			DrawRect(FLinearColor(0.75f, 0.82f, 0.84f, GA), GX, GY, 2.0f * U + 1.0f, 1.5f * U + 0.5f);
		}
	}
}

void AMainMenuHUD::DrawMenuScreen(float W, float H, float U, float Time, const FLinearColor& Accent, bool bSoviet)
{
	const float MarginX = W * 0.075f;
	const FLinearColor Ink(0.86f, 0.91f, 0.90f, 1.0f);
	const FLinearColor Dim(0.42f, 0.53f, 0.56f, 0.95f);

	DrawPixelText(TEXT("TEK GAME STUDIO PRESENTS"), MarginX, H * 0.105f, SnapPixel(2.5f * U), Dim);

	// Title block with a soft drop shadow.
	const float TitlePx = SnapPixel(13.5f * U);
	const float TitleY = H * 0.155f;
	const FLinearColor Shadow(0.0f, 0.0f, 0.0f, 0.75f);
	DrawPixelText(TEXT("COLD WAR"), MarginX + TitlePx * 0.6f, TitleY + TitlePx * 0.6f, TitlePx, Shadow);
	DrawPixelText(TEXT("COLD WAR"), MarginX, TitleY, TitlePx, Ink);
	const float Line2Y = TitleY + 8.4f * TitlePx;
	DrawPixelText(TEXT("SUB SIM"), MarginX + TitlePx * 0.6f, Line2Y + TitlePx * 0.6f, TitlePx, Shadow);
	DrawPixelText(TEXT("SUB SIM"), MarginX, Line2Y, TitlePx, Accent);

	const float SubPx = SnapPixel(3.2f * U);
	const float SubY = Line2Y + 8.6f * TitlePx + H * 0.018f;
	DrawPixelText(TEXT("USS NAUTILUS  SSN-571"), MarginX, SubY, SubPx, FLinearColor(0.72f, 0.80f, 0.82f, 1.0f));
	DrawPixelText(bSoviet ? TEXT("SOVIET NAVY  1954 - 1962") : TEXT("US NAVY  1954 - 1962  ALTERNATE HISTORY"),
		MarginX, SubY + 9.5f * SubPx, SnapPixel(2.3f * U), Dim);

	// Divider above the menu.
	DrawRect(FLinearColor(Accent.R, Accent.G, Accent.B, 0.55f), MarginX, H * 0.448f, W * 0.30f, FMath::Max(1.5f, 2.0f * U));

	// Menu rows.
	const float RowY0 = GetRowStartY(H);
	const float RowH = GetRowHeight(H);
	const float LabelPx = SnapPixel(4.2f * U);
	for (int32 i = 0; i < 5; ++i)
	{
		const float Y = RowY0 + i * RowH;
		const bool bSelected = (i == SelectedIndex);
		const FLinearColor ItemColor = bSelected ? Accent : FLinearColor(0.70f, 0.79f, 0.81f, 0.92f);
		if (bSelected)
		{
			const float Blink = 0.65f + 0.35f * FMath::Sin(Time * 5.0f);
			DrawPixelText(TEXT(">"), MarginX, Y, LabelPx, FLinearColor(Accent.R, Accent.G, Accent.B, Blink));
		}
		DrawPixelText(FString::Printf(TEXT("%02d"), i + 1), MarginX + 11.0f * LabelPx, Y, LabelPx, bSelected ? ItemColor : Dim);
		DrawPixelText(GMainItems[i], MarginX + 21.0f * LabelPx, Y, LabelPx, ItemColor);
		if (bSelected)
		{
			const float UnderW = 21.0f * LabelPx + PixelTextWidth(GMainItems[i], LabelPx) + 2.0f * LabelPx;
			DrawRect(FLinearColor(Accent.R, Accent.G, Accent.B, 0.65f), MarginX, Y + 8.3f * LabelPx, UnderW, FMath::Max(1.0f, LabelPx * 0.22f));
		}
	}

	// Footer hints (drawn over the bottom letterbox bar).
	const float HintPx = SnapPixel(2.2f * U);
	DrawPixelText(TEXT("UP/DOWN  MOVE    ENTER  SELECT    ESC  BACK"), MarginX, H * 0.951f, HintPx, FLinearColor(0.48f, 0.58f, 0.60f, 0.95f));
	const FString RightText = TEXT("M1 TITLE SCREEN  BUILD 0.2");
	DrawPixelText(RightText, W - MarginX - PixelTextWidth(RightText, HintPx), H * 0.951f, HintPx, FLinearColor(0.40f, 0.50f, 0.52f, 0.85f));
}

void AMainMenuHUD::DrawSettingsScreen(float W, float H, float U, float Time, const FLinearColor& Accent, bool bSoviet, int32 SeaState)
{
	const float MarginX = W * 0.075f;
	const FLinearColor Ink(0.86f, 0.91f, 0.90f, 1.0f);
	const FLinearColor Dim(0.42f, 0.53f, 0.56f, 0.95f);

	DrawPixelText(TEXT("TEK GAME STUDIO PRESENTS"), MarginX, H * 0.105f, SnapPixel(2.5f * U), Dim);
	DrawPixelText(TEXT("SETTINGS"), MarginX, H * 0.17f, SnapPixel(9.0f * U), Ink);
	DrawRect(FLinearColor(Accent.R, Accent.G, Accent.B, 0.55f), MarginX, H * 0.36f, W * 0.26f, FMath::Max(1.5f, 2.0f * U));

	const float RowY0 = GetRowStartY(H);
	const float RowH = GetRowHeight(H);
	const float LabelPx = SnapPixel(3.6f * U);
	const float ValueX = MarginX + W * 0.30f;
	const FString Values[4] =
	{
		bSoviet ? FString(TEXT("< SOVIET NAVY >")) : FString(TEXT("< US NAVY >")),
		FString::Printf(TEXT("< %d >"), SeaState),
		bShowFilmGrain ? FString(TEXT("< ON >")) : FString(TEXT("< OFF >")),
		FString()
	};

	for (int32 i = 0; i < 4; ++i)
	{
		const float Y = RowY0 + i * RowH;
		const bool bSelected = (i == SelectedIndex);
		const FLinearColor ItemColor = bSelected ? Accent : FLinearColor(0.70f, 0.79f, 0.81f, 0.92f);
		if (bSelected)
		{
			const float Blink = 0.65f + 0.35f * FMath::Sin(Time * 5.0f);
			DrawPixelText(TEXT(">"), MarginX, Y, LabelPx, FLinearColor(Accent.R, Accent.G, Accent.B, Blink));
		}
		DrawPixelText(GSettingLabels[i], MarginX + 8.0f * LabelPx, Y, LabelPx, ItemColor);
		if (!Values[i].IsEmpty())
		{
			DrawPixelText(Values[i], ValueX, Y, LabelPx, ItemColor);
		}
		if (bSelected)
		{
			const float UnderEnd = Values[i].IsEmpty()
				? MarginX + 8.0f * LabelPx + PixelTextWidth(GSettingLabels[i], LabelPx) + 2.0f * LabelPx
				: ValueX + PixelTextWidth(Values[i], LabelPx) + 2.0f * LabelPx;
			DrawRect(FLinearColor(Accent.R, Accent.G, Accent.B, 0.65f), MarginX, Y + 8.3f * LabelPx, UnderEnd - MarginX, FMath::Max(1.0f, LabelPx * 0.22f));
		}
	}

	const float HintPx = SnapPixel(2.2f * U);
	DrawPixelText(TEXT("LEFT/RIGHT  CHANGE    ENTER  SELECT    ESC  BACK"), MarginX, H * 0.951f, HintPx, FLinearColor(0.48f, 0.58f, 0.60f, 0.95f));
}

void AMainMenuHUD::DrawCreditsScreen(float W, float H, float U, const FLinearColor& Accent)
{
	const float MarginX = W * 0.075f;
	const FLinearColor Ink(0.86f, 0.91f, 0.90f, 1.0f);
	const FLinearColor Dim(0.50f, 0.60f, 0.62f, 0.95f);

	DrawPixelText(TEXT("TEK GAME STUDIO PRESENTS"), MarginX, H * 0.105f, SnapPixel(2.5f * U), Dim);
	DrawPixelText(TEXT("COLD WAR SUB SIM"), MarginX, H * 0.18f, SnapPixel(8.0f * U), Ink);
	DrawRect(FLinearColor(Accent.R, Accent.G, Accent.B, 0.55f), MarginX, H * 0.315f, W * 0.30f, FMath::Max(1.5f, 2.0f * U));

	const float LinePx = SnapPixel(2.9f * U);
	const float LineGap = H * 0.050f;
	for (int32 i = 0; i < 6; ++i)
	{
		DrawPixelText(GCreditLines[i], MarginX, H * 0.40f + i * LineGap, LinePx, i == 0 ? Ink : Dim);
	}

	const float HintPx = SnapPixel(2.2f * U);
	DrawPixelText(TEXT("ENTER OR ESC  RETURN"), MarginX, H * 0.951f, HintPx, FLinearColor(0.48f, 0.58f, 0.60f, 0.95f));
}
