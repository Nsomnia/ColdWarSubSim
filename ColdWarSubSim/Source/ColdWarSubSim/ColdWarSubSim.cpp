// ColdWarSubSim — module implementation (skeleton, UE 5.8).
#include "ColdWarSubSim.h"

void FColdWarSubSimModule::StartupModule()
{
	UE_LOG(LogTemp, Log, TEXT("ColdWarSubSim module starting up."));
}

void FColdWarSubSimModule::ShutdownModule()
{
	UE_LOG(LogTemp, Log, TEXT("ColdWarSubSim module shutting down."));
}

IMPLEMENT_MODULE(FColdWarSubSimModule, ColdWarSubSim)
