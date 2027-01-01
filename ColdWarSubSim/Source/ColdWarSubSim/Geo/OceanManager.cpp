// UOceanManager — built-in Water plugin backend (WTR-01/WTR-02, UE 5.9) with a
// plugin-free procedural swell fallback.
//
// The Water path is verified 2026-12-24 headless/GUI on UE 5.9.0 against a
// WaterBodyOcean actor in /Game/Maps/WTR_Spike (Docs/14-Water-Terrain-Research.md).
// The fallback (four deep-water swell trains, WMO significant-wave-height table)
// is written, not yet compiled: it keeps UOceanManager answering in worlds with
// no water body (e.g. a bare title-screen map) and is the sea the title screen
// animation follows (UI/MainMenuHUD.cpp).
#include "OceanManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "WaterBodyActor.h"
#include "WaterBodyComponent.h"
#include "WaterBodyTypes.h"

namespace
{
	// One swell train: heading (degrees, 0 = +X), wavelength (cm), share of energy, phase offset.
	struct FColdWarSwell
	{
		float DirectionDegrees;
		float WavelengthCm;
		float AmplitudeWeight;
		float Phase;
	};

	// Shares sum to 2.03; amplitudes are normalised by the sum in ComputeSwellHeightCm.
	const FColdWarSwell GColdWarSwells[] =
	{
		{ 35.0f, 18000.0f, 1.00f, 0.0f },
		{ 78.0f, 11000.0f, 0.55f, 1.7f },
		{ 128.0f, 6200.0f, 0.30f, 3.1f },
		{ 210.0f, 3400.0f, 0.18f, 4.4f }
	};

	const float GColdWarGravityCm = 981.0f;
}

UOceanManager::UOceanManager()
{
}

float UOceanManager::GetSignificantWaveHeightCm(int32 Beaufort)
{
	// World Meteorological Organization sea-state table, rounded to cm.
	static const float TableCm[13] =
	{
		0.0f, 10.0f, 30.0f, 60.0f, 100.0f, 160.0f, 250.0f,
		350.0f, 480.0f, 650.0f, 850.0f, 1100.0f, 1400.0f
	};
	return TableCm[FMath::Clamp(Beaufort, 0, 12)];
}

float UOceanManager::ComputeSwellHeightCm(FVector UnrealPosition) const
{
	const float TimeSeconds = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
	const float HsCm = GetSignificantWaveHeightCm(SeaStateBeaufort) * FMath::Max(0.0f, WaveHeightScale);
	if (HsCm <= 0.0f)
	{
		return 0.0f;
	}

	float WeightSum = 0.0f;
	for (const FColdWarSwell& Swell : GColdWarSwells)
	{
		WeightSum += Swell.AmplitudeWeight;
	}

	// Deep-water dispersion: omega = sqrt(g * k). Positions are cm, so g is in cm/s^2.
	float Height = 0.0f;
	for (const FColdWarSwell& Swell : GColdWarSwells)
	{
		const float K = 2.0f * PI / Swell.WavelengthCm;
		const float Omega = FMath::Sqrt(GColdWarGravityCm * K);
		const float AngleRad = FMath::DegreesToRadians(Swell.DirectionDegrees);
		const float PhaseArg = K * (FMath::Cos(AngleRad) * UnrealPosition.X + FMath::Sin(AngleRad) * UnrealPosition.Y)
			- Omega * TimeSeconds + Swell.Phase;
		const float Amplitude = (HsCm * 0.5f) * (Swell.AmplitudeWeight / WeightSum);
		Height += FMath::Cos(PhaseArg) * Amplitude;
	}
	return Height;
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
	if (QueryWaterAt(UnrealPosition, Surface, Wave, Depth))
	{
		return Wave;
	}
	if (!FindWaterBodyAt(UnrealPosition))
	{
		return ComputeSwellHeightCm(UnrealPosition);
	}
	return 0.0f;
}

void UOceanManager::SetSeaState(int32 Beaufort)
{
	SeaStateBeaufort = FMath::Clamp(Beaufort, 0, 12);
	// Sea state -> wave-height scale. Beaufort 0 (glassy) ~ 0.1x, 6 (strong
	// breeze) ~ 1x, 12 (hurricane) ~ 4x. The M1 slice uses the plugin's own
	// wave settings; this scale is a gameplay multiplier on top of them.
	WaveHeightScale = FMath::Lerp(0.1f, 4.0f, static_cast<float>(SeaStateBeaufort) / 12.0f);
	UE_LOG(LogTemp, Log, TEXT("UOceanManager: sea state set to Beaufort %d (Hs %.0f cm)."),
		SeaStateBeaufort, GetSignificantWaveHeightCm(SeaStateBeaufort) * FMath::Max(0.0f, WaveHeightScale));
}

bool UOceanManager::IsUnderwater(FVector UnrealPosition)
{
	FVector Surface;
	float Wave = 0.0f;
	float Depth = 0.0f;
	if (QueryWaterAt(UnrealPosition, Surface, Wave, Depth))
	{
		return UnrealPosition.Z < Surface.Z;
	}
	if (!FindWaterBodyAt(UnrealPosition))
	{
		// No water body: the procedural swell is the surface, sea level Z = 0 in the local ENU frame.
		return UnrealPosition.Z < ComputeSwellHeightCm(UnrealPosition);
	}
	return false;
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
	const FVector BowPoint = FVector(BoatOriginCm.X, BoatOriginCm.Y, 0.0) + Forward * HalfLen;
	const FVector SternPoint = FVector(BoatOriginCm.X, BoatOriginCm.Y, 0.0) - Forward * HalfLen;

	FVector Surface;
	float Depth = 0.0f;
	const bool bBow = QueryWaterAt(BowPoint, Surface, OutBowWaveHeightCm, Depth);
	const bool bStern = QueryWaterAt(SternPoint, Surface, OutSternWaveHeightCm, Depth);
	if (!bBow && !bStern && !FindWaterBodyAt(BoatOriginCm))
	{
		// No water body anywhere: the procedural swell is the authoritative sea surface.
		OutBowWaveHeightCm = ComputeSwellHeightCm(BowPoint);
		OutSternWaveHeightCm = ComputeSwellHeightCm(SternPoint);
		return true;
	}
	return bBow && bStern;
}
