// UGeoCoordinateSubsystem — stub implementation (skeleton, UE 5.8).
#include "Geo/GeoCoordinateSubsystem.h"

UGeoCoordinateSubsystem::UGeoCoordinateSubsystem()
{
}

FVector UGeoCoordinateSubsystem::GeodeticToUnreal(FGeodeticPosition Position)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UGeoCoordinateSubsystem::GeodeticToUnreal not implemented."));
	return FVector::ZeroVector;
}

FGeodeticPosition UGeoCoordinateSubsystem::UnrealToGeodetic(FVector UnrealPosition)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UGeoCoordinateSubsystem::UnrealToGeodetic not implemented."));
	return FGeodeticPosition();
}

void UGeoCoordinateSubsystem::SetReferenceOrigin(FGeodeticPosition NewOrigin)
{
	UE_LOG(LogTemp, Warning, TEXT("TODO: UGeoCoordinateSubsystem::SetReferenceOrigin not implemented."));
}
