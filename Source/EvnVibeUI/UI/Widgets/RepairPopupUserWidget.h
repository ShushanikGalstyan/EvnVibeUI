#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "RepairPopupUserWidget.generated.h"

class UTextBlock;
class UImage;
class UWidgetSwitcher;
class UCancelButtonBase;
class UConfirmButtonBase;
class UGarageVM;
class UServiceVM;
class UCarBuildVM;

/**
 * "REPAIR LADA PRIORA?" confirmation popup.
 * WidgetSwitcherContent: index 0 = details (opened), index 1 = after Repair was pressed.
 */
UCLASS(Abstract)
class EVNVIBEUI_API URepairPopupUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Gives the popup its data. Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void SetVMs(UGarageVM* InGarageVM, UServiceVM* InServiceVM, UCarBuildVM* InCarBuildVM);

	DECLARE_MULTICAST_DELEGATE(FOnRepairPopupEvent);
	FOnRepairPopupEvent OnRepaired;
	FOnRepairPopupEvent OnClosed;

	/** Same as pressing the Confirm / Cancel button (used when the owner screen receives E / ESC). */
	void Confirm() { HandleConfirmClicked(); }
	void Cancel()  { HandleCancelClicked(); }

protected:
	/** Deactivate + OnClosed. */
	void Close();
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	virtual void NativeDestruct() override;

	void Refresh();
	void UpdateTitle();
	void UpdateConfirmPrice();
	void UnbindVMs();
	void HandleConfirmClicked();
	void HandleCancelClicked();

	UPROPERTY(Transient) TObjectPtr<UGarageVM> GarageVM;
	UPROPERTY(Transient) TObjectPtr<UServiceVM> ServiceVM;
	UPROPERTY(Transient) TObjectPtr<UCarBuildVM> CarBuildVM;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextTitle;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherContent;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextCurrentHP;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextRepairCost;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextMoneyAfter;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCancelButtonBase> CancelButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UConfirmButtonBase> ConfirmButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageHeaderBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBodyBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageFooterBackground;
};
