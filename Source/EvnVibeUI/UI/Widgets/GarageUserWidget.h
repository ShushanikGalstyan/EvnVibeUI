#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Engine/DataTable.h"
#include "Input/UIActionBindingHandle.h"
#include "GarageUserWidget.generated.h"

class UImage;
class USizeBox;
class UWidgetAnimation;
class UTextBlock;
class UCommonButtonBase;
class UGarageVM;
class UServiceVM;
class UCarBuildVM;
class UMenuButtonBase;
class UServiceButtonBase;
class UStatUserWidget;
class UCurrentBuildUserWidget;
class UKeyHintUserWidget;
class URepairPopupUserWidget;
class UKeepLastVehiclePopupUserWidget;
class UCarDataAsset;
class UGlobalHeaderUserWidget;

UCLASS(Abstract)
class EVNVIBEUI_API UGarageUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UGarageUserWidget(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintPure) UGarageVM* GetGarageVM() const { return GarageVM; }
	UFUNCTION(BlueprintPure) UCarBuildVM* GetCarBuildVM() const { return CarBuildVM; }

	/** SWAP CAR pressed -> the main screen switches to Swap Car. */
	DECLARE_MULTICAST_DELEGATE(FOnGarageEvent);
	FOnGarageEvent OnSwapCarRequested;
	/** SELL CAR pressed while selected -> the main screen switches to Sell Car. */
	FOnGarageEvent OnSellCarRequested;
	/** CUSTOMIZE pressed while selected -> the main screen switches to Customize. */
	FOnGarageEvent OnCustomizeRequested;

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeDestruct() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** Selected menu button changed -> footer becomes "<LABEL> / Exit Garage". */
	void HandleMenuButtonSelected(UMenuButtonBase* Button);
	UMenuButtonBase* GetSelectedMenuButton() const;
	FDelegateHandle MenuSelectedHandle;
	/** Button + frame of the last menu selection: the click that selects a button must not also open its screen. */
	TWeakObjectPtr<UMenuButtonBase> LastSelectedButton;
	uint64 LastSelectedFrame = 0;
	/** true = Button was already selected before this press (2nd press opens the screen). Otherwise selects it. */
	bool SelectOrConfirm(UMenuButtonBase* Button);

	UFUNCTION() void HandleRideClicked();
	UFUNCTION() void HandleSwapCarClicked();
	UFUNCTION() void HandleCustomizeClicked();
	UFUNCTION() void HandleSellCarClicked();
	UFUNCTION() void HandleRepairClicked();
	UFUNCTION() void HandleCarWashClicked();

	UFUNCTION(BlueprintImplementableEvent) void OnMenuAction(FName Action);

	// --- Common input (CommonUI input action rows: E / ESC / P)
	void HandleSelectAction();
	void HandleBackAction();
	void HandleEditPlateAction();
	void HandleButtonFocused(UCommonButtonBase* Button);

	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle SelectAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BackAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle EditPlateAction;

	TArray<FUIActionBindingHandle> ActionHandles;
	TWeakObjectPtr<UCommonButtonBase> CurrentButton;

	UPROPERTY(Transient) TObjectPtr<UGarageVM> GarageVM;
	UPROPERTY(Transient) TObjectPtr<UCarBuildVM> CarBuildVM;
	UPROPERTY(Transient) TObjectPtr<UServiceVM> RepairVM;
	UPROPERTY(Transient) TObjectPtr<UServiceVM> CarWashVM;

	/** Title + MONEY / REPUTATION / FOLLOWERS (WBP_GlobalHeader). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UGlobalHeaderUserWidget> GlobalHeaderUserWidget;

	// Old inline header (kept optional until it is replaced by GlobalHeaderUserWidget in WBP_Garage).
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextTitle;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TextDrivePersonalize;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TextMaintenance;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UStatUserWidget> MoneyStatUserWidget;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UStatUserWidget> ReputationStatUserWidget;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UStatUserWidget> FollowersStatUserWidget;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UMenuButtonBase> RideButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UMenuButtonBase> SwapCarButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UMenuButtonBase> CustomizeButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UMenuButtonBase> SellCarButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UServiceButtonBase> RepairButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UServiceButtonBase> CarWashButtonBase;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCurrentBuildUserWidget> CurrentBuildUserWidget;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> SelectKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> ExitKey;

	/** Repair confirmation popup (opened by the Repair button). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<URepairPopupUserWidget> RepairPopup;
	/** Repair issue block: collapsed by default. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<USizeBox> SizeBoxRepairIssue;

	/** "KEEP YOUR LAST VEHICLE" popup (found by class, any instance name). Shown instead of Sell Car with <= 1 usable car. */
	UPROPERTY(Transient) TObjectPtr<UKeepLastVehiclePopupUserWidget> KeepLastVehiclePopup;
	/** DA_Cars: used to count usable vehicles before opening Sell Car. */
	UPROPERTY(EditAnywhere, Category = "Garage") TObjectPtr<UCarDataAsset> CarsData;
	int32 GetUsableVehicleCount() const;
	bool IsAnyPopupOpen() const;

	/** "Repair complete" / "Car wash complete" + its show animation. */
	void ShowStatusInfo(const FText& InStatus);
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextStatus;
	UPROPERTY(Transient, meta = (BindWidgetAnimOptional)) TObjectPtr<UWidgetAnimation> ShowStatusInfoAnim;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageHeaderBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageFooterBackground;
};
