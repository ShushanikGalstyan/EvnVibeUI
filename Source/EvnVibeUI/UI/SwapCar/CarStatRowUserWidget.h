#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CarStatRowUserWidget.generated.h"

class UTextBlock;
class UProgressBar;

/** "Handling ............ 70" + bar under it. */
UCLASS(Abstract)
class EVNVIBEUI_API UCarStatRowUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** InPercent: 0..1 bar fill. */
	UFUNCTION(BlueprintCallable) void SetValue(const FText& InValue, float InPercent);

protected:
	virtual void NativePreConstruct() override;

	/** Row name set per instance in the Designer ("Handling", "Top Speed", ...). */
	UPROPERTY(EditAnywhere, Category = "Stat") FText Label;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextLabel;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextValue;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UProgressBar> ProgressBarValue;
};
