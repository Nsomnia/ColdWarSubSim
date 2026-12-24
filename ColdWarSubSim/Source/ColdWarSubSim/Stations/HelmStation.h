// AHelmStation — Helm station: rudder, engine telegraph, course and speed orders.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Where the boat is driven. Rudder angle, engine telegraph / shaft RPM, course and speed orders — given by the player or the watch officer. The helm repeater shows course, speed and rudder angle.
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
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float RudderAngle = 0.0f;

	// Ordered speed in knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float OrderedSpeedKnots = 0.0f;

	// Order a rudder angle.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetRudder(float Angle);

	// Order a speed via the telegraph.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetSpeed(float Knots);

};
