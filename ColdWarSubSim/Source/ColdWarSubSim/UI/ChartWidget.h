// UChartWidget — Chart widget: coastline, bathymetry, contacts, time controls.
// (Skeleton, UE 5.8 — boilerplate only, not verified in the editor.
//  The chart table as a fullscreen view: coastline and bathymetry, contacts with error ellipses, patrol area, and time-compression controls. The strategic UI (see Docs/02-Game-Design.md).
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChartWidget.generated.h"

UCLASS(Blueprintable, BlueprintType)
class COLDWARSUBSIM_API UChartWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UChartWidget(const FObjectInitializer& ObjectInitializer);



};
