// UHelmWidget — Helm widget: course, speed, rudder, depth repeaters.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  Repeaters for the helm and dive stations: course, speed, rudder angle, ordered vs actual depth. For the player at a station and for the officer's reports.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HelmWidget.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UHelmWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UHelmWidget(const FObjectInitializer& ObjectInitializer);



};
