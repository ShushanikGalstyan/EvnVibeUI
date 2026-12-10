#pragma once

#include "CoreMinimal.h"
#include "PaintColor.generated.h"

/** One color swatch on the Customize screen ("Graphite", #4A4B50). */
USTRUCT(BlueprintType)
struct EVNVIBEUI_API FPaintColor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Paint") FText Name;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Paint") FLinearColor Color = FLinearColor::White;
	/** "Custom" swatch: opens the custom color picker instead of previewing a fixed color. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Paint") bool bIsCustom = false;
};
