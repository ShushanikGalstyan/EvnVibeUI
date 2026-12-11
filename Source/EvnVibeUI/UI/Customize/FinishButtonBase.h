#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "UI/Customize/PaintFinish.h"
#include "FinishButtonBase.generated.h"

class UImage;
class UTextBlock;

/** SOLID / METALLIC / MATTE / PEARL button. Selected = orange background + dark text. */
UCLASS(Abstract)
class EVNVIBEUI_API UFinishButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UFinishButtonBase(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintPure) EPaintFinish GetFinish() const { return Finish; }
	/** Selected look without broadcasting a click. */
	UFUNCTION(BlueprintCallable) void SetFinishSelected(bool bInSelected);

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnSelected(bool bBroadcast) override;
	virtual void NativeOnDeselected(bool bBroadcast) override;
	void UpdateVisuals();

	UPROPERTY(EditAnywhere, Category = "Finish") EPaintFinish Finish = EPaintFinish::Solid;
	UPROPERTY(EditAnywhere, Category = "Finish") FLinearColor SelectedTextColor = FLinearColor(FColor(0x1A, 0x0E, 0x08));
	UPROPERTY(EditAnywhere, Category = "Finish") FLinearColor NormalTextColor   = FLinearColor(FColor(0xA6, 0xA6, 0xA6));

	/** "METALLIC" (filled from Finish). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextLabel;
	/** Orange gradient, visible only when selected. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageSelected;
};
