// UTrimAndDivePlanes — Trim and dive planes: depth-keeping and attitude control.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Bow and stern planes plus trim tanks. Depth-keeping is a skill: the planes' authority depends on speed, and trim must be right or the boat porpoises. Works with BallastSystem — the planes fly the boat, the tanks set its weight.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TrimAndDivePlanes.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UTrimAndDivePlanes : public UActorComponent
{
	GENERATED_BODY()

public:
	UTrimAndDivePlanes();

	// Bow plane angle in degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float BowPlaneAngle = 0.0f;

	// Stern plane angle in degrees.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float SternPlaneAngle = 0.0f;

	// Set both plane angles.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetPlaneAngles(float Bow, float Stern);

	// Automatic depth-keeping (officer or auto mode).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void HoldDepth(float TargetDepth);

};
