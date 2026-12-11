#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "Engine/DataTable.h"
#include "Input/Events.h"
#include "DialogButtonBase.generated.h"

class UImage;
class UTextBlock;
class UHorizontalBox;

/** Base for popup buttons: label set in the Designer, key hint from InputAction. */
UCLASS(Abstract)
class EVNVIBEUI_API UDialogButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	/** Narrow buttons: "label [key]" centered instead of the wide side paddings. */
	UFUNCTION(BlueprintCallable) void CenterContent();
	UFUNCTION(BlueprintCallable) void SetInputAction(const FDataTableRowHandle& InAction);
	/** Overrides LabelText. */
	UFUNCTION(BlueprintCallable) void SetLabel(const FText& InText);
	/** Shows / hides ImageIcon (hidden by default). */
	UFUNCTION(BlueprintCallable) void SetIconVisible(bool bInVisible);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void HandleTriggeringActionCommited() override;
	virtual void HandleTriggeringActionCommited(bool& bPassthrough) override;

	/** CommonUI fires on any Additional Key alone. A modifier there (Ctrl / Shift / Alt) means a combo: "Ctrl+S" only together. */
	bool IsComboIncomplete() const;
	void HandlePreInputKeyDown(const FKeyEvent& KeyEvent);
	FKeyEvent LastKeyEvent;
	FDelegateHandle PreInputKeyHandle;

	void ApplyInputAction();
	void UpdateTextKey();

	/** "[E]" / "[ESC]" — keyboard key of InputAction. */
	FText GetInputActionKeyText() const;

	/** Row in DT_CommonInputActions. Pressing that key clicks this button; TextKey shows the key. */
	UPROPERTY(EditAnywhere, Category = "Dialog") FDataTableRowHandle InputAction;

	/** Text written into TextLabel. Empty -> TextLabel keeps the text typed in the WBP. */
	UPROPERTY(EditAnywhere, Category = "Dialog") FText LabelText;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextLabel;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextKey;
	/** "label [key]" row inside the button. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UHorizontalBox> HorizontalBoxContent;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
	/** Icon after the label (check mark). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidget> ImageIcon;

	bool bIconVisible = false;

	// --- CenterContent paddings
	UPROPERTY(EditAnywhere, Category = "Dialog") FMargin CenteredKeyPadding = FMargin(10.f, 0.f, 0.f, 0.f);
	UPROPERTY(EditAnywhere, Category = "Dialog") FMargin CenteredContentPadding = FMargin(0.f);
};
