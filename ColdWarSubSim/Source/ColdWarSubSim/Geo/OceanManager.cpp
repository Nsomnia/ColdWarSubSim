// UOceanManager — built-in Water plugin backend (WTR-01/WTR-02, UE 5.9).
//
// Verified 2026-12-24 headless/GUI on UE 5.9.0 against a WaterBodyOcean actor
// in /Game/Maps/WTR_Spike (see Docs/14-Water-Terrain-Research.md).
#include "OceanManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "WaterBodyActor.h"
#include "WaterBodyComponent.h"
#include "WaterBodyTypes.h"

UOceanManager::UOceanManager()
{
}

UWaterBodyComponent* UOceanManager::FindWaterBodyAt(const FVector& UnrealPosition) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}
	// Small worlds and the M1 slice have one or two water bodies; iterate and
	// let the plugin's own query decide containment (TryQueryWaterInfoClosestToWorldLocation
	// returns an error for points outside the body).
	for (TActorIterator<AWaterBody> It(World); It; ++It)
	{
		if (UWaterBodyComponent* Comp = (*It)->GetWaterBodyComponent())
		{
			return Comp;
		}
	}
	return nullptr;
}

bool UOceanManager::QueryWaterAt(FVector UnrealPosition, FVector& OutSurfaceLocation, float& OutWaveHeightCm, float& OutDepthCm)
{
	OutSurfaceLocation = UnrealPosition;
	OutWaveHeightCm = 0.0f;
	OutDepthCm = 0.0f;

	UWaterBodyComponent* Comp = FindWaterBodyAt(UnrealPosition);
	if (!Comp)
	{
		return false;
	}

	const EWaterBodyQueryFlags Flags =
		EWaterBodyQueryFlags::ComputeLocation
		| EWaterBodyQueryFlags::ComputeNormal
		| EWaterBodyQueryFlags::ComputeVelocity
		| EWaterBodyQueryFlags::ComputeDepth
		| EWaterBodyQueryFlags::IncludeWaves;

	const TValueOrError<FWaterBodyQueryResult, EWaterBodyQueryError> Query =
		Comp->TryQueryWaterInfoClosestToWorldLocation(UnrealPosition, Flags);
	if (!Query.HasValue())
	{
		return false;
	}

	const FWaterBodyQueryResult& Result = Query.GetValue();
	OutSurfaceLocation = Result.GetWaterSurfaceLocation();
	OutDepthCm = Result.GetWaterSurfaceDepth();
	// WaveInfo.Height is the wave offset above the water plane in cm, already
	// damped by AttenuationFactor near shores/masks (Requires IncludeWaves).
	OutWaveHeightCm = Result.GetWaveInfo().Height * WaveHeightScale;
	return true;
}

float UOceanManager::GetWaveHeightAt(FVector UnrealPosition)
{
	FVector Surface;
	float Wave = 0.0f;
	float Depth = 0.0f;
	QueryWaterAt(UnrealPosition, Surface, Wave, Depth);
	return Wave;
}

void UOceanManager::SetSeaState(int32 Beaufort)
{
	SeaStateBeaufort = FMath::Clamp(Beaufort, 0, 12);
	// Sea state -> wave-height scale. Beaufort 0 (glassy) ~ 0.1x, 6 (strong
	// breeze) ~ 1x, 12 (hurricane) ~ 4x. The M1 slice uses the plugin's own
	// wave settings; this scale is a gameplay multiplier on top of them.
	WaveHeightScale = FMath::Lerp(0.1f, 4.0f, static_cast<float>(SeaStateBeaufort) / 12.0f);
}

bool UOceanManager::IsUnderwater(FVector UnrealPosition)
{
	FVector Surface;
	float Wave = 0.0f;
	float Depth = 0.0f;
	if (!QueryWaterAt(UnrealPosition, Surface, Wave, Depth))
	{
		return false;
	}
	return UnrealPosition.Z < Surface.Z;
}

bool UOceanManager::SampleBoatWaveHeight(FVector BoatOriginCm, float YawDeg, float HalfLengthCm,
	float& OutBowWaveHeightCm, float& OutSternWaveHeightCm)
{
	OutBowWaveHeightCm = 0.0f;
	OutSternWaveHeightCm = 0.0f;

	// Bow is +X in the boat frame (the hull is modelled with +X bow), so the
	// bow offset is HalfLengthCm along the heading, the stern the opposite.
	const float YawRad = FMath::DegreesToRadians(YawDeg);
	const FVector Forward(FMath::Cos(YawRad), FMath::Sin(YawRad), 0.0);
	const float HalfLen = FMath::Max(0.0f, HalfLengthCm);
	FVector Surface;
	float Depth = 0.0f;
	const bool bBow = QueryWaterAt(FVector(BoatOriginCm.X, BoatOriginCm.Y, 0.0) + Forward * HalfLen,
		Surface, OutBowWaveHeightCm, Depth);
	const bool bStern = QueryWaterAt(FVector(BoatOriginCm.X, BoatOriginCm.Y, 0.0) - Forward * HalfLen,
		Surface, OutSternWaveHeightCm, Depth);
	return bBow && bStern;
}
