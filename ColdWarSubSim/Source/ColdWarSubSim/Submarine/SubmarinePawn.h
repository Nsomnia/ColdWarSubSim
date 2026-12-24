// ASubmarinePawn — Base submarine pawn: the boat in the world (player or AI).
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The boat itself, in the world. Owns the movement component and the system components (ballast, planes, propulsion, reactor, electrical, damage control, crew) and exposes the boat's state — depth, speed, course, trim, noise — to stations, AI and UI. Player boats and AI boats are the same class: the AI drives it through the same systems, so AI boats behave like boats, not hit-point bars.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Geo/GeodeticPosition.h"
#include "SubmarinePawn.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API ASubmarinePawn : public APawn
{
	GENERATED_BODY()

public:
	ASubmarinePawn();

	// Authoritative position (lat/long/depth).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FGeodeticPosition GeodeticPosition;

	// Current speed in knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float SpeedKnots = 0.0f;

	// Current depth in metres (positive down).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float DepthMeters = 0.0f;

	// Current course, 0-360.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float CourseDegrees = 0.0f;

	// Radiated noise level (dB) — the detection model's main input.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float NoiseLevel = 0.0f;

	// Order a depth; the dive/ballast systems carry it out.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetOrderedDepth(float NewDepth);

	// Order a speed; propulsion carries it out.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetOrderedSpeed(float Knots);

	// Order a course; helm carries it out.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetOrderedCourse(float Degrees);

	// Sea-floor clearance via BathymetryService.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetDepthUnderKeel();

};
