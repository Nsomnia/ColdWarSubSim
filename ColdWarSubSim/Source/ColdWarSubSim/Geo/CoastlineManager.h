// UCoastlineManager — Coastline data: distance to land, harbour lookup, grounding checks.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Owns the processed coastline data (Natural Earth polygons, baked distance-field tiles — see Docs/03-World-Ocean.md). Answers 'how far am I from land', 'am I about to ground', and which hand-built theatre level covers a lat/long. The ocean material's foam/shallow colour reads the same distance field.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Geo/GeodeticPosition.h"
#include "CoastlineManager.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UCoastlineManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UCoastlineManager();

	// Distance to land that triggers a grounding warning.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float GroundingWarningMeters = 0.0f;

	// Signed distance to the nearest coastline (negative = on land).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	double DistanceToLandMeters(FGeodeticPosition Position);

	// Hand-built theatre level covering a position, or empty.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	FString FindTheatreForPosition(FGeodeticPosition Position);

	// True when a position is on land (grounding check).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool IsPositionOnLand(FGeodeticPosition Position);

};
