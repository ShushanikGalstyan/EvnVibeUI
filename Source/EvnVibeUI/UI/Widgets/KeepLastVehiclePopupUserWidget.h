#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "KeepLastVehiclePopupUserWidget.generated.h"

class UTextBlock;
class UCancelButtonBase;
class UConfirmButtonBase;

/**
 * "KEEP YOUR LAST VEHICLE" popup: shown instead of Sell Car when the player owns only one usable vehicle.
 * Back [Esc] closes it; "Cannot sell" is shown but not interactable.
 * Texts (title, description, labels) are set in the Designer; code fills only the numbers.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UKeepLastVehiclePopupUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** "Usable vehicles owned ... 1". Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void SetUsableVehicleCount(int32 InCount);

	/** Same as pressing Back (used when the owner screen receives ESC). */
	UFUNCTION(BlueprintCallable) void Cancel();

	DECLARE_MULTICAST_DELEGATE(FOnPopupClosed);
	FOnPopupClosed OnClosed;

protected:
	virtual void NativePreConstruct() override;
	/** Writes the texts below into the child widgets. */
	void ApplyLabels();
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** Value written into TextSellingStatus. */
	UPROPERTY(EditAnywhere, Category = "Keep Last Vehicle") FText SellingStatus = NSLOCTEXT("KeepLastVehicle", "Unavailable", "Unavailable");

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextUsableCount;
	/** "Selling status ... Unavailable". */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextSellingStatus;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCancelButtonBase> CancelButtonBase;
	/** "Cannot sell": no price, not interactable. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UConfirmButtonBase> ConfirmButtonBase;

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText CancelText = NSLOCTEXT("KeepLastVehicle", "CancelLabel", "Back");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ConfirmText = NSLOCTEXT("KeepLastVehicle", "ConfirmLabel", "Cannot sell");
};
