// AAircraftAIController — AI pilot of a maritime patrol aircraft: barriers, datum searches.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  MPA behaviour: barrier patrols (GIUK gap), datum searches, sonobuoy laying, MAD runs, attack runs with torpedoes/depth charges. Aircraft are fuel-limited — they arrive, search and leave. A submarine that stays deep and quiet outlasts them; one that snorkels under a patrol gets found.
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Geo/GeodeticPosition.h"
#include "AircraftAIController.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API AAircraftAIController : public AAIController
{
	GENERATED_BODY()

public:
	AAircraftAIController();

	// Fuel state; the aircraft leaves when it runs low.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	float FuelRemainingPercent = 0.0f;

	// 'Barrier', 'Search', 'Attack', 'Return'.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ColdWarSubSim")
	FString CurrentTask;

	// Fly to a datum and search it.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void SearchDatum(FGeodeticPosition Datum);

	// Lay a sonobuoy field.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void LaySonobuoyField(FGeodeticPosition Centre);

	// Attack a contact.
	UFUNCTION(BlueprintCallable, Category = "ColdWarSubSim")
	void AttackContact(int32 ContactId);

};
