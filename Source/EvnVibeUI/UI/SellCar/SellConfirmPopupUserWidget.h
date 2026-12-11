#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "UI/SwapCar/CarInfo.h"
#include "SellConfirmPopupUserWidget.generated.h"

class UTextBlock;
class UCancelButtonBase;
class UConfirmButtonBase;

/**
 * "SELL BMW 3 SERIES (E46)?" confirmation popup (inside WBP_SellCar).
 * Keep vehicle [Esc] closes it, Sell · +$42,000 [E] confirms the sale.
 * Static labels ("Sale price", "Money after sale", button labels) are set in the Designer.
 */
UCLASS(Abstract)
class EVNVIBEUI_API USellConfirmPopupUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Fills title, description, sale price, money after sale and the confirm button price. Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void Setup(const FCarInfo& InCar, int64 InCurrentMoney, const FText& InActiveCarName);

	/** Same as pressing the buttons (used when the owner screen receives E / ESC). */
	UFUNCTION(BlueprintCallable) void Confirm();
	UFUNCTION(BlueprintCallable) void Cancel();

	DECLARE_MULTICAST_DELEGATE(FOnPopupEvent);
	FOnPopupEvent OnSellConfirmed;
	FOnPopupEvent OnClosed;

protected:
	/** Deactivate + OnClosed. */
	void Close();
	virtual void NativePreConstruct() override;
	/** Writes the texts below into the child widgets. */
	void ApplyLabels();
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** "SELL BMW 3 SERIES (E46)?" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextTitle;
	/** "The BMW 3 Series (E46) and its saved customization will leave your collection. Your active Lada Priora remains available." */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextDescription;
	/** "$42,000" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextSalePrice;
	/** "$532,272" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextMoneyAfter;
	/** "Keep vehicle [Esc]" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCancelButtonBase> CancelButtonBase;
	/** "Sell · +$42,000 [E]" (price from SetPrice) */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UConfirmButtonBase> ConfirmButtonBase;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText TitleFormat = NSLOCTEXT("SellConfirm", "Title", "SELL {0}?");
	UPROPERTY(EditAnywhere, Category = "Texts") FText DescriptionFormat = NSLOCTEXT("SellConfirm", "Desc", "The {0} and its saved customization will leave your collection. Your active {1} remains available.");

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText CancelText = NSLOCTEXT("SellConfirm", "CancelLabel", "Keep vehicle");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ConfirmText = NSLOCTEXT("SellConfirm", "ConfirmLabel", "Sell");
};
