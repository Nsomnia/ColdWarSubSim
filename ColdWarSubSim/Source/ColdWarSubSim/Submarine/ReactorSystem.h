// UReactorSystem — Reactor: S2W plant — rods, pressure, temperature, steam, SCRAM.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The nuclear heart. Control-rod position sets power; primary pressure and temperature follow steam demand from propulsion. Mismanage it and the plant trips — or worse. SCRAM shuts it down and leaves the boat on battery/drift until it can be restarted. On Subnut difficulty the player watches these numbers the way a real engineer officer would; on lower difficulties the officer handles it.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ReactorSystem.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COLDWARSUBSIM_API UReactorSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UReactorSystem();

	// Control-rod insertion, 0 (out) to 100 (in).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float RodPositionPercent = 0.0f;

	// Primary loop temperature in Celsius.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float PrimaryTemperatureC = 0.0f;

	// Primary loop pressure in MPa.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float PrimaryPressureMPa = 0.0f;

	// Move the control rods.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SetRodPosition(float Percent);

	// Emergency shutdown (SCRAM).
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void Scram();

	// True while the reactor is shut down.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	bool IsScrammed();

};
