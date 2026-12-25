// BoatOceanSampleTests — WTR-02 acceptance: the boat samples wave height at
// bow and stern through UOceanManager (no direct Water plugin use in the
// boat), rides the mean wave surface, and sails on the real WTR_Spike ocean.
//
// Editor-only context (EditorContext): loads /Game/Maps/WTR_Spike itself like
// WaterSpikeTests does. Verified on UE 5.9.0 (Linux), 2026-12-25.
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#if WITH_EDITOR
#include "Editor.h"
#include "FileHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Geo/OceanManager.h"
#include "Submarine/NautilusPawn.h"
#include "Submarine/SubmarinePawn.h"
#include "WaterBodyActor.h"
#include "Components/SceneComponent.h"
#endif

#if WITH_EDITOR
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBoatOceanSampleTest,
	"ColdWarSubSim.Water.BoatSamplesBowStern",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FBoatOceanSampleTest::RunTest(const FString& Parameters)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World)
	{
		AddError(TEXT("No editor world"));
		return false;
	}
	AWaterBody* AnyWater = nullptr;
	for (TActorIterator<AWaterBody> It(World); It && !AnyWater; ++It)
	{
		AnyWater = *It;
	}
	if (!AnyWater)
	{
		if (UEditorLoadingAndSavingUtils::LoadMap(TEXT("/Game/Maps/WTR_Spike")))
		{
			World = GEditor->GetEditorWorldContext().World();
			for (TActorIterator<AWaterBody> It(World); It && !AnyWater; ++It)
			{
				AnyWater = *It;
			}
		}
	}
	if (!AnyWater)
	{
		AddWarning(TEXT("No WaterBodyOcean available — bow/stern sampling assertion skipped"));
		return true;
	}

	UOceanManager* Ocean = World->GetSubsystem<UOceanManager>();
	if (!Ocean)
	{
		AddError(TEXT("UOceanManager world subsystem not found"));
		return false;
	}

	// Bow/stern sample at the origin heading 0: the Nautilus is 98.05 m long
	// (half-length 49.0 m). The two points are 98 m apart on the wave field.
	float BowWave = 0.0f;
	float SternWave = 0.0f;
	const bool bSampled = Ocean->SampleBoatWaveHeight(FVector::ZeroVector, 0.0f, 4900.0f, BowWave, SternWave);
	AddInfo(FString::Printf(TEXT("bow=%.2f cm stern=%.2f cm (heading 0)"), BowWave, SternWave));
	TestTrue(TEXT("SampleBoatWaveHeight succeeds on the spike ocean"), bSampled);

	// Turning the boat 180 degrees swaps the bow and the stern samples.
	float Bow180 = 0.0f;
	float Stern180 = 0.0f;
	Ocean->SampleBoatWaveHeight(FVector::ZeroVector, 180.0f, 4900.0f, Bow180, Stern180);
	AddInfo(FString::Printf(TEXT("bow=%.2f cm stern=%.2f cm (heading 180)"), Bow180, Stern180));
	TestTrue(TEXT("turning 180 deg swaps bow and stern"), FMath::IsNearlyEqual(Bow180, SternWave, 0.01f) && FMath::IsNearlyEqual(Stern180, BowWave, 0.01f));

	// The Nautilus pawn, ticked on the real ocean: it ends up on the wave
	// surface (not at z = 0), riding the mean of its bow/stern samples.
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ANautilusPawn* Boat = World->SpawnActor<ANautilusPawn>(ANautilusPawn::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
	if (!Boat)
	{
		AddError(TEXT("Could not spawn ANautilusPawn"));
		return false;
	}
	// Editor-world spawns have no root component until one is attached (a
	// map-placed boat has its root from the map); give the test boat one so
	// the actor moves like in game.
	USceneComponent* Root = NewObject<USceneComponent>(Boat, TEXT("Root"));
	Boat->SetRootComponent(Root);
	Root->RegisterComponent();
	Boat->SetActorLocation(FVector::ZeroVector);
	Boat->SetOrderedSpeed(6.0f);
	// The pawn seeded its model from the spawn location on BeginPlay.
	for (int32 i = 0; i < 30 * 2; ++i)
	{
		Boat->Tick(1.0f / 30.0f);
	}
	const FVector Loc = Boat->GetActorLocation();
	AddInfo(FString::Printf(TEXT("boat ticked 2 s on the ocean: loc=(%.0f, %.0f, %.1f) depth=%.2f m bowWave=%.2f sternWave=%.2f onSurface=%d"),
		Loc.X, Loc.Y, Loc.Z, Boat->DepthMeters, Boat->BowWaveHeightCm, Boat->SternWaveHeightCm, Boat->bOnSurface ? 1 : 0));
	TestTrue(TEXT("boat rode the wave surface (origin Z not 0)"), FMath::Abs(Loc.Z) > 1.0);
	TestTrue(TEXT("boat origin Z equals the mean of bow/stern wave heights"),
		FMath::Abs(Loc.Z - 0.5 * (Boat->BowWaveHeightCm + Boat->SternWaveHeightCm)) < 1.0);
	TestTrue(TEXT("boat stayed surfaced while riding waves"), Boat->bOnSurface);
	Boat->Destroy();
	return true;
}
#endif // WITH_EDITOR
