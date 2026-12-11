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
	UFUNCTION(BlueprintCallable) void Confirm() { HandleConfirmClicked(); }
	UFUNCTION(BlueprintCallable) void Cancel()  { HandleCancelClicked(); }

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

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText TitleFormat = NSLOCTEXT("RepairPopup", "Title", "REPAIR {0}?");
	UPROPERTY(EditAnywhere, Category = "Texts") FText HPChangeFormat = NSLOCTEXT("RepairPopup", "HPChange", "{0} \u2192 100%");

	// --- Indices in WidgetSwitcherContent
	UPROPERTY(EditAnywhere, Category = "Content", meta = (ClampMin = "0")) int32 ContentIndexDetails = 0;
	UPROPERTY(EditAnywhere, Category = "Content", meta = (ClampMin = "0")) int32 ContentIndexRepaired = 1;

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText CancelText = NSLOCTEXT("RepairPopup", "CancelLabel", "Cancel");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ConfirmText = NSLOCTEXT("RepairPopup", "ConfirmLabel", "Repair");
};
