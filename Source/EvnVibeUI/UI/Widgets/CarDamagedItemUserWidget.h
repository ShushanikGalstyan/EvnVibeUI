#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CarDamagedItemUserWidget.generated.h"

class UTextBlock;

/** One line of the CarDamaged list: "Lada Priora · 0% HP". */
UCLASS(Abstract)
class EVNVIBEUI_API UCarDamagedItemUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** InPercent is 0..100. */
	UFUNCTION(BlueprintCallable) void SetCar(const FText& InCarName, int32 InPercent);

protected:
	/** "Lada Priora" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextCarName;
	/** "0% HP" (the dot between them is static in the WBP). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextHPInfo;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText HPFormat = NSLOCTEXT("CarDamagedItem", "HP", "{0}% HP");
};
