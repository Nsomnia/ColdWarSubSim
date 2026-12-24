// USonarWidget — Sonar widget: waterfall, narrowband tonals, tracking.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The sonar screen as a fullscreen station view: broadband waterfall, narrowband tonal lines, bearing-time recorder, tracked-contact list. Drawn from SonarStation data — the widget shows, the station knows.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SonarWidget.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API USonarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	USonarWidget(const FObjectInitializer& ObjectInitializer);



};
