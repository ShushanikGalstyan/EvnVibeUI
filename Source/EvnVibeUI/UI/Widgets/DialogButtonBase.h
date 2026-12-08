#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "Engine/DataTable.h"
#include "DialogButtonBase.generated.h"

class UImage;
class UTextBlock;

/** Base for popup buttons: label set in the Designer, key hint from InputAction. */
UCLASS(Abstract)
class EVNVIBEUI_API UDialogButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetInputAction(const FDataTableRowHandle& InAction);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;

	void ApplyInputAction();
	void UpdateTextKey();

	/** "[E]" / "[ESC]" — keyboard key of InputAction. */
	FText GetInputActionKeyText() const;

	/** Row in DT_CommonInputActions. Pressing that key clicks this button; TextKey shows the key. */
	UPROPERTY(EditAnywhere, Category = "Dialog") FDataTableRowHandle InputAction;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextLabel;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
};
