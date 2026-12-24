// UContactManager — stub implementation (skeleton, UE 5.8).
#include "AI/ContactManager.h"

UContactManager::UContactManager()
{
}

int32 UContactManager::AddContact(FString Classification, FGeodeticPosition Position)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UContactManager::AddContact not implemented."));
	return 0;
}

void UContactManager::UpdateContact(int32 ContactId, FGeodeticPosition Position, float Confidence)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UContactManager::UpdateContact not implemented."));
}

void UContactManager::DropContact(int32 ContactId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UContactManager::DropContact not implemented."));
}
