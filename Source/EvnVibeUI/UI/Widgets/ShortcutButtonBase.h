#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "Engine/DataTable.h"
#include "Styling/SlateBrush.h"
#include "ShortcutButtonBase.generated.h"

class UImage;
class UTextBlock;

/**
 * Footer shortcut: icon + label ("←→ Select character", "× Save", "○ Cancel").
 * The icon brush is set in the WBP / per instance; LabelText fills TextLabel (empty -> icon only, e.g. "←").
 * InputAction: pressing that key clicks the button.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UShortcutButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetLabel(const FText& InText);
	UFUNCTION(BlueprintCallable) void SetInputAction(const FDataTableRowHandle& InAction);

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;

	/** Row in DT_CommonInputActions (NavLeft, NavRight, Save, ...). */
	UPROPERTY(EditAnywhere, Category = "Shortcut") FDataTableRowHandle InputAction;
	/** Written into TextLabel. Empty -> no text (icon only). */
	UPROPERTY(EditAnywhere, Category = "Shortcut") FText LabelText;
	/** Empty -> the widget keeps what is set in the WBP. */
	UPROPERTY(EditAnywhere, Category = "Shortcut") FSlateBrush IconBrush;
	/** Hides the border (plain hints like "←→ Select character"); Save / Cancel keep it. */
	UPROPERTY(EditAnywhere, Category = "Shortcut") bool bShowBorder = true;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextLabel;
	/** Key / gamepad icon (set the brush in the Designer). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageIcon;
	/** Outline (visible when bShowBorder). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBorder;
};
