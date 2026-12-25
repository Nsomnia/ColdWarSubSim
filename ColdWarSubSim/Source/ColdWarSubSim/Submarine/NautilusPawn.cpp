// ANautilusPawn — USS Nautilus (SSN-571) specifics on the M1 boat.
#include "NautilusPawn.h"

ANautilusPawn::ANautilusPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	// USS Nautilus (SSN-571), Content/Data/DT_Submarines.csv row SSN571:
	// 21-22 kn surfaced, 24 kn submerged, six bow 21-in tubes, no deck gun,
	// nuclear (does not snorkel). The M1 dive model uses 21.5 kn surfaced / 24 kn.
	ReactorPowerPercent = 100.0f;
	TorpedoTubesBow = 6;
	GetMutableDynamicsTuning().MaxSpeedKnots = 24.0f;
	GetMutableDynamicsTuning().SurfacedMaxSpeedKnots = 21.5f;
}

void ANautilusPawn::ScramReactor()
{
	// SCRAM drops reactor power to zero and the boat loses propulsion
	// (it coasts to a stop). Full reactor plant dynamics are M3/M4.
	ReactorPowerPercent = 0.0f;
	SetOrderedSpeed(0.0f);
}

bool ANautilusPawn::CanSnorkel()
{
	// No snorkel: Nautilus is nuclear (Docs/04-Ships-Submarines.md).
	return false;
}
