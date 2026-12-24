// UCrewWidget — Crew widget: roster, morale, skills, promotions.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The roster view: officers and enlisted by department, with skill, morale, fatigue and rank — and the promotion/medal actions that belong to port time.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CrewWidget.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UCrewWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UCrewWidget(const FObjectInitializer& ObjectInitializer);



};
