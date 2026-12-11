#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "MenuButtonBase.generated.h"

class UImage;
class UTextBlock;

/** RIDE / SWAP CAR / CUSTOMIZE / SELL CAR */
UCLASS(Abstract)
class EVNVIBEUI_API UMenuButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UMenuButtonBase(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable) void SetLabel(const FText& InText);
	/** LabelText, or the text typed on TextLabel if it is empty. */
	UFUNCTION(BlueprintPure) FText GetLabel() const;

	/** Selects this button and deselects every other menu button (only one selected at a time). */
	UFUNCTION(BlueprintCallable) void SelectExclusive();

	/** Fired when this button becomes the selected one. */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnMenuButtonSelected, UMenuButtonBase*);
	static FOnMenuButtonSelected OnAnyMenuButtonSelected;

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeOnClicked() override;
	virtual void NativeOnSelected(bool bBroadcast) override;
	virtual void NativeOnDeselected(bool bBroadcast) override;

	void UpdateSelectionVisuals();

	/** All live menu buttons (RIDE / SWAP CAR / CUSTOMIZE / SELL CAR). */
	static TArray<TWeakObjectPtr<UMenuButtonBase>> MenuButtons;

	/** Label color while selected (#0B0B0C) / not selected (#C6C6C6). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu") FLinearColor SelectedTextColor = FLinearColor(FColor(0x0B, 0x0B, 0x0C));
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu") FLinearColor NormalTextColor   = FLinearColor(FColor(0xC6, 0xC6, 0xC6));

	UPROPERTY(Transient) FText LabelText;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextLabel;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
	/** Visible only while the button is selected. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageArrow;
};
