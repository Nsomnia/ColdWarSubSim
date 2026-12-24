// UDetectionModel — stub implementation (skeleton, UE 5.8).
#include "AI/DetectionModel.h"

UDetectionModel::UDetectionModel()
{
}

float UDetectionModel::PassiveDetectionProbability(int32 SensorId, int32 TargetId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UDetectionModel::PassiveDetectionProbability not implemented."));
	return 0.0f;
}

float UDetectionModel::ActiveDetectionRange(int32 SensorId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UDetectionModel::ActiveDetectionRange not implemented."));
	return 0.0f;
}

float UDetectionModel::CounterDetectionProbability(int32 EmitterId)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UDetectionModel::CounterDetectionProbability not implemented."));
	return 0.0f;
}
