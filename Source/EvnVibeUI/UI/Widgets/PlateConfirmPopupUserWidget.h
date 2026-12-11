#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "PlateConfirmPopupUserWidget.generated.h"

class UTextBlock;
class UCancelButtonBase;
class UConfirmButtonBase;

/** "SAVE PLATE NUMBER?" confirmation popup (WBP_PlateConfirmPopup), opened by Save while editing the plate. */
UCLASS(Abstract)
class EVNVIBEUI_API UPlateConfirmPopupUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Fills the fields. Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void Setup(const FText& InVehicle, const FText& InPlate, int64 InMoney);
	UFUNCTION(BlueprintPure) int32 GetPrice() const { return Price; }

	DECLARE_MULTICAST_DELEGATE(FOnPlateConfirmEvent);
	/** Save pressed (and affordable). Broadcast after the popup is closed. */
	FOnPlateConfirmEvent OnConfirmed;

	UFUNCTION(BlueprintCallable) void Confirm();
	UFUNCTION(BlueprintCallable) void Cancel();

protected:
	virtual void NativePreConstruct() override;
	/** Writes the texts below into the child widgets. */
	void ApplyLabels();
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** Cost of a new plate. */
	UPROPERTY(EditAnywhere, Category = "Plate") int32 Price = 500;

	bool bCanAfford = false;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextVehicle;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextNewPlate;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextCost;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextMoneyAfter;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCancelButtonBase> CancelButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UConfirmButtonBase> ConfirmButtonBase;

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText CancelText = NSLOCTEXT("PlateConfirm", "CancelLabel", "Cancel");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ConfirmText = NSLOCTEXT("PlateConfirm", "ConfirmLabel", "Save");
};
