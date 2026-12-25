// UOceanManager — pure C++ swell model (compile unverified on UE 5.9; no plugin needed).
// Four deep-water swell trains at fixed headings. Height is a sum of cosines with
// deep-water dispersion (omega = sqrt(g * k), g = 981 cm/s^2, positions in cm),
// scaled so the total equals the significant wave height for the Beaufort sea state.
// This is the M1 stand-in for Oceanology's wave query and the reference the title
// screen animation follows (see UI/MainMenuHUD.cpp).
#include "OceanManager.h"
#include "Engine/World.h"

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

	// Shares sum to 2.03; amplitudes are normalised by the sum in GetWaveHeightAt.
	const FColdWarSwell GColdWarSwells[] =
	{
		{ 35.0f, 18000.0f, 1.00f, 0.0f },
		{ 78.0f, 11000.0f, 0.55f, 1.7f },
		{ 128.0f, 6200.0f, 0.30f, 3.1f },
		{ 210.0f, 3400.0f, 0.18f, 4.4f }
	};

	const float GColdWarGravityCm = 981.0f;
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

float UOceanManager::GetWaveHeightAt(FVector UnrealPosition)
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

void UOceanManager::SetSeaState(int32 Beaufort)
{
	SeaStateBeaufort = FMath::Clamp(Beaufort, 0, 12);
	UE_LOG(LogTemp, Log, TEXT("UOceanManager: sea state set to Beaufort %d (Hs %.0f cm)."),
		SeaStateBeaufort, GetSignificantWaveHeightCm(SeaStateBeaufort) * FMath::Max(0.0f, WaveHeightScale));
}

bool UOceanManager::IsUnderwater(FVector UnrealPosition)
{
	// Sea level is Z = 0 in the local ENU frame; Z is up in Unreal.
	return UnrealPosition.Z < GetWaveHeightAt(UnrealPosition);
}
