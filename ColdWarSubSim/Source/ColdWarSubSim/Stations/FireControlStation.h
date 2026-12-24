// AFireControlStation — Fire control (TDC): target solution, gyro angles, spread.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The Torpedo Data Computer. Target course/speed/range, angle on the bow, gyro angles and spread — computed from periscope or sonar bearings, with the Mk 19 plotter as the working surface. On Landlubber the TDC solves itself; on Subnut the player solves it with a stopwatch and the plotter.
#pragma once

#include "CoreMinimal.h"
#include "Stations/StationBase.h"
#include "FireControlStation.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AFireControlStation : public AStationBase
{
	GENERATED_BODY()

public:
	AFireControlStation();

	// Solution: target course in degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float TargetCourse = 0.0f;

	// Solution: target speed in knots.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float TargetSpeedKnots = 0.0f;

	// Solution: target range in yards.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float TargetRangeYards = 0.0f;

	// Feed a bearing/range observation into the solution.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void UpdateSolution(float Bearing, float Range);

	// Gyro angle for the next torpedo.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	float GetGyroAngle();

	// True when the solution is good enough to fire on.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool IsSolutionValid();

};
