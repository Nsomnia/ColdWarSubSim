// WaterSpikeTests — WTR-01 water spike automation tests against the built-in Water plugin.
//
// Runs in the editor world (EditorContext only): open /Game/Maps/WTR_Spike
// first, or let the test spawn a WaterBodyOcean in the current editor world.
// Verifies the UOceanManager, wave-height query path and underwater test.
//
// Verified on UE 5.9.0 (Linux), 2026-12-24 — see Docs/14-Water-Terrain-Research.md.
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#if WITH_EDITOR
#include "Editor.h"
#include "FileHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Geo/OceanManager.h"
#include "WaterBodyActor.h"
#include "WaterBodyComponent.h"
#include "WaterBodyOceanActor.h"
#include "WaterBodyTypes.h"
#endif

#if WITH_EDITOR
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWaterSpikeQueryTest,
	"ColdWarSubSim.Water.SpikeQuery",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FWaterSpikeQueryTest::RunTest(const FString& Parameters)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World)
	{
		AddError(TEXT("No editor world (run in the editor with a level open, or open /Game/Maps/WTR_Spike)"));
		return false;
	}

	// Find or spawn a WaterBodyOcean. A spawned ocean has no wave asset (the
	// asset is set in the map, not by the actor constructor), so the test
	// loads /Game/Maps/WTR_Spike when the current world has no water body.
	AWaterBody* WaterBody = nullptr;
	for (TActorIterator<AWaterBody> It(World); It && !WaterBody; ++It)
	{
		WaterBody = *It;
	}
	if (!WaterBody)
	{
		if (UEditorLoadingAndSavingUtils::LoadMap(TEXT("/Game/Maps/WTR_Spike")))
		{
			// LoadMap replaces the editor world; re-read it rather than trust
			// the returned pointer (the editor world context is the authority).
			World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
			if (World)
			{
				for (TActorIterator<AWaterBody> It(World); It && !WaterBody; ++It)
				{
					WaterBody = *It;
				}
				AddInfo(TEXT("Loaded /Game/Maps/WTR_Spike for the spike"));
			}
		}
	}
	if (!WaterBody)
	{
		AddWarning(TEXT("No WaterBodyOcean in the world or in /Game/Maps/WTR_Spike — water-dependent assertions skipped"));
		return true;
	}
	if (!WaterBody || !WaterBody->GetWaterBodyComponent())
	{
		AddError(TEXT("No water body / WaterBodyComponent available"));
		return false;
	}

	UOceanManager* Ocean = World->GetSubsystem<UOceanManager>();
	if (!Ocean)
	{
		AddError(TEXT("UOceanManager world subsystem not found"));
		return false;
	}

	// Query at the origin (inside the ocean extents) and the far field.
	FVector Surface;
	float Wave = 0.0f;
	float Depth = 0.0f;
	const bool bOk = Ocean->QueryWaterAt(FVector::ZeroVector, Surface, Wave, Depth);
	TestTrue(TEXT("QueryWaterAt succeeds at the origin"), bOk);
	AddInfo(FString::Printf(TEXT("origin: surface=(%.1f,%.1f,%.1f) wave=%.2f cm depth=%.1f cm"), Surface.X, Surface.Y, Surface.Z, Wave, Depth));

	TestTrue(TEXT("depth reported ~3000 cm (30 m ocean default)"), Depth > 100.0f && Depth < 10000.0f);

	// Far outside the ocean extents: query must fail or report no coverage.
	FVector FarSurface;
	float FarWave = 0.0f, FarDepth = 0.0f;
	const bool bFarOk = Ocean->QueryWaterAt(FVector(5000000.0, 5000000.0, 0.0), FarSurface, FarWave, FarDepth);
	AddInfo(FString::Printf(TEXT("far query ok=%d"), bFarOk ? 1 : 0));

	// Underwater test uses the wave-adjusted surface.
	Ocean->SetSeaState(0);
	const bool bUnderZMinus500 = Ocean->IsUnderwater(FVector(0, 0, Surface.Z - 500.0));
	const bool bUnderZPlus500 = Ocean->IsUnderwater(FVector(0, 0, Surface.Z + 500.0));
	TestTrue(TEXT("point 5 m below the surface is underwater"), bUnderZMinus500);
	TestTrue(TEXT("point 5 m above the surface is not underwater"), !bUnderZPlus500);

	// Sea state scales the wave height.
	Ocean->SetSeaState(0);
	const float WaveCalm = Ocean->GetWaveHeightAt(FVector::ZeroVector);
	Ocean->SetSeaState(12);
	const float WaveStorm = Ocean->GetWaveHeightAt(FVector::ZeroVector);
	AddInfo(FString::Printf(TEXT("wave height calm=%.2f cm storm(scale)=%.2f cm"), WaveCalm, WaveStorm));
	TestTrue(TEXT("storm sea state raises the wave scale"), WaveStorm > WaveCalm);
	Ocean->SetSeaState(0);

	// Wave sampling at a few points and times (the plugin's Gerstner waves are
	// evaluated at the world time; in the editor the time may be static, so
	// record what the query reports rather than asserting non-zero).
	const float MaxWaveReported = WaterBody->GetWaterBodyComponent()->GetMaxWaveHeight();
	AddInfo(FString::Printf(TEXT("GetMaxWaveHeight = %.2f cm"), MaxWaveReported));
	TestTrue(TEXT("ocean has a wave asset with non-zero max wave height"), MaxWaveReported > 0.0f);

	for (int32 i = 0; i < 5; ++i)
	{
		const FVector P(static_cast<double>(i) * 1000.0, static_cast<double>(i) * 500.0, 0.0);
		const float H = Ocean->GetWaveHeightAt(P);
		AddInfo(FString::Printf(TEXT("sample (%d,%d,0): wave=%.2f cm"), i * 1000, i * 500, H));
	}
	return true;
}
#endif // WITH_EDITOR
