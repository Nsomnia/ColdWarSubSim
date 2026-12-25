// AStationBase — operable station base (M1-04: focus/use/leave toggling).
#include "StationBase.h"

AStationBase::AStationBase()
{
	PrimaryActorTick.bCanEverTick = true;
	StationName = TEXT("Station");
	bPlayerOperating = false;
}

void AStationBase::Interact()
{
	// Toggling: the player uses the station (bPlayerOperating = true) and
	// uses it again to step away; the effectiveness value is 1.0 for the
	// player (officer skill modifiers arrive with the crew system, M4-02).
	bPlayerOperating = !bPlayerOperating;
}

void AStationBase::AssignOfficer(FString OfficerId)
{
	AssignedOfficerId = OfficerId;
}

float AStationBase::GetEffectiveness()
{
	// M1: the player operates at full effectiveness; an assigned officer is
	// assumed competent (1.0) until the crew skill model exists (M4).
	return 1.0f;
}
