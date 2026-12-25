// UColdWarGameInstance — campaign lifecycle and title-screen selections (partially implemented;
// compile unverified on UE 5.9). Save slots arrive with the campaign manager in M4.
#include "ColdWarGameInstance.h"

UColdWarGameInstance::UColdWarGameInstance()
{
}

void UColdWarGameInstance::StartNewCampaign(FString Side, FString InStartingBoatId)
{
	CampaignSide = Side;
	StartingBoatId = InStartingBoatId;
	bIsNewCampaign = true;
	ActiveSaveSlot = FString::Printf(TEXT("Campaign_%s_01"), *CampaignSide);
	UE_LOG(LogTemp, Log, TEXT("ColdWarGameInstance: new campaign side=%s boat=%s slot=%s sea state=%d."),
		*CampaignSide, *StartingBoatId, *ActiveSaveSlot, MenuSeaState);
}

void UColdWarGameInstance::LoadCampaign(FString SaveSlot)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UColdWarGameInstance::LoadCampaign not implemented."));
}

void UColdWarGameInstance::SaveCampaign()
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UColdWarGameInstance::SaveCampaign not implemented."));
}
