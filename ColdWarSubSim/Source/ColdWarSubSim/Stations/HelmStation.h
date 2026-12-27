// AHelmStation — Helm station: rudder, engine telegraph, course and speed orders.
// (M1-04 — an operable station: the orders it receives are forwarded to the
//  player's ASubmarinePawn (the boat the station is aboard, or the first boat
//  in the world). SetRudder -> boat rudder, SetSpeed -> boat ordered speed,
//  SetCourse -> boat course order. A station not aboard a boat logs a warning
//  and keeps its own order values, so Blueprint defaults still show.)
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "HelmStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AHelmStation : public AStationBase
{
	GENERATED_BODY()

public:
	AHelmStation();

	// Ordered rudder angle, -35 to +35 degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Helm")
	float RudderAngle = 0.0f;

	// Ordered speed in knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Helm")
	float OrderedSpeedKnots = 0.0f;

	// Ordered course in degrees (0-360); the boat turns toward it.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim|Helm")
	float OrderedCourseDegrees = 0.0f;

	// Order a rudder angle, -35 to +35 degrees.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Helm")
	void SetRudder(float Angle);

	// Order a speed via the telegraph (knots).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Helm")
	void SetSpeed(float Knots);

	// Order a course, degrees (0-360).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Helm")
	void SetCourse(float Degrees);

	// The boat this station controls (first ASubmarinePawn found in the
	// world when not aboard a specific one).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim|Helm")
	class ASubmarinePawn* GetControlledBoat() const;
};
