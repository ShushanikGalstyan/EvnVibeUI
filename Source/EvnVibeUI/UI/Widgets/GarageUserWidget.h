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
class UPlateConfirmPopupUserWidget;
class UServiceButtonBase;
class UStatUserWidget;
class UCurrentBuildUserWidget;
class UKeyHintUserWidget;
class URepairPopupUserWidget;
class UKeepLastVehiclePopupUserWidget;
class UCarDataAsset;
class UGlobalHeaderUserWidget;
class UShortcutButtonBase;

UCLASS(Abstract)
class EVNVIBEUI_API UGarageUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:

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
	/** Writes the texts below into the child widgets. */
	void ApplyLabels();
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeDestruct() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** Selected menu button changed -> footer becomes "<LABEL> / Exit Garage". */
	void HandleMenuButtonSelected(UMenuButtonBase* Button);
	UMenuButtonBase* GetSelectedMenuButton() const;
	FDelegateHandle MenuSelectedHandle;
	/** Button + frame of the last menu selection: the click that selects a button must not also open its screen. */
	UPROPERTY(Transient) TWeakObjectPtr<UMenuButtonBase> LastSelectedButton;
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
	// NativeOnInitialized steps
	void CreateVMs();
	void BindVMsToViews();
	/** Click -> handler; hover / focus -> current button for E. */
	void SetupMenuButtons();
	void BindInputActions();
	/** Plate footer keys: each button is clicked by its own input row. */
	void SetupPlateKeys();
	/** Button -> its click handler (E on the focused button calls the same one). */
	TMap<TWeakObjectPtr<UCommonButtonBase>, void (UGarageUserWidget::*)()> ButtonHandlers;
	/** Ride / Swap Car / Customize / Sell Car. */
	TArray<UMenuButtonBase*> GetMenuButtons() const;
	/** Pays and fills the service to 100% if affordable; shows DoneStatus. */
	void TryBuyService(UServiceVM* Service, const FText& DoneStatus);

	// --- Edit plate mode (P): title "EDIT PLATE" + plate shortcuts in the footer instead of Select / Exit
	void EnterPlateEdit();
	void ExitPlateEdit(bool bSave);
	bool IsPlateConfirmOpen() const;
	/** Footer Save: opens "SAVE PLATE NUMBER?". */
	void HandleSavePlate();
	/** Footer Cancel / ESC: closes the popup, or leaves the edit mode. */
	void HandleCancelPlate();
	/** Popup confirmed: pays and saves the plate. */
	void HandlePlateConfirmed();
	void SetFooterMode(bool bInPlateEdit);
	bool bEditingPlate = false;
	FText TitleBeforePlateEdit;
	/** Visibility of the other footer widgets before plate editing (restored on exit). */
	UPROPERTY(Transient) TMap<TWeakObjectPtr<UWidget>, ESlateVisibility> FooterVisibilityBeforePlateEdit;
	void HandleButtonFocused(UCommonButtonBase* Button);

	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle SelectAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BackAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle EditPlateAction;

	TArray<FUIActionBindingHandle> ActionHandles;
	UPROPERTY(Transient) TWeakObjectPtr<UCommonButtonBase> CurrentButton;

	UPROPERTY(Transient) TObjectPtr<UGarageVM> GarageVM;
	UPROPERTY(Transient) TObjectPtr<UCarBuildVM> CarBuildVM;
	UPROPERTY(Transient) TObjectPtr<UServiceVM> RepairVM;
	UPROPERTY(Transient) TObjectPtr<UServiceVM> CarWashVM;

	/** Title + MONEY / REPUTATION / FOLLOWERS (WBP_GlobalHeader). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UGlobalHeaderUserWidget> GlobalHeader;

	// Old inline header (kept optional until it is replaced by GlobalHeader in WBP_Garage).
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
	/** Edit plate footer (collapsed outside plate editing): "← → Select character", "↑ ↓ Change", "× Save", "○ Cancel".
	    NavLeftKey / NavUpKey: icon only; SelectCharacterKey (→) / ChangeKey (↓) carry the text. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UShortcutButtonBase> NavLeftKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UShortcutButtonBase> SelectCharacterKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UShortcutButtonBase> NavUpKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UShortcutButtonBase> ChangeKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UShortcutButtonBase> SavePlateButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UShortcutButtonBase> CancelPlateButtonBase;

	/** Repair confirmation popup (opened by the Repair button). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<URepairPopupUserWidget> RepairPopup;
	/** Repair issue block: collapsed by default. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<USizeBox> SizeBoxRepairIssue;

	/** "KEEP YOUR LAST VEHICLE" popup (found by class, any instance name). Shown instead of Sell Car with <= 1 usable car. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeepLastVehiclePopupUserWidget> KeepLastVehiclePopup;
	/** "SAVE PLATE NUMBER?" (WBP_PlateConfirmPopup), opened by Save while editing the plate. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UPlateConfirmPopupUserWidget> PlateConfirmPopup;
	/** Writes the StartCarIndex car of CarsData to CarBuildVM (localized class / index texts). */
	void WriteStartCarToVM();

	/** DA_Cars: used to count usable vehicles before opening Sell Car. */
	UPROPERTY(EditAnywhere, Category = "Garage") TObjectPtr<UCarDataAsset> CarsData;
	int32 GetUsableVehicleCount() const;
	bool IsAnyPopupOpen() const;

	/** "Repair complete" / "Car wash complete" + its show animation. */
	void ShowStatusInfo(const FText& InStatus);
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextStatus;
	UPROPERTY(Transient, meta = (BindWidgetAnimOptional)) TObjectPtr<UWidgetAnimation> ShowStatusInfoAnim;

	/** "LICENSE PLATE SAVED": its show animation is played after the new plate is paid. */
	void ShowPlateSaved(int32 Cost);
	UPROPERTY(Transient, meta = (BindWidgetAnimOptional)) TObjectPtr<UWidgetAnimation> ShowPlateSavedAnim;
	UPROPERTY(Transient, meta = (BindWidgetAnimOptional)) TObjectPtr<UWidgetAnimation> ShowInsufficientFundsAnim;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> PlateCost;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextTagline;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageHeaderBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageFooterBackground;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText RepairCompleteText = NSLOCTEXT("Garage", "RepairComplete", "Repair complete");
	UPROPERTY(EditAnywhere, Category = "Texts") FText CarWashCompleteText = NSLOCTEXT("Garage", "CarWashComplete", "Car wash complete");
	UPROPERTY(EditAnywhere, Category = "Texts") FText EditPlateTitleText = NSLOCTEXT("Garage", "EditPlateTitle", "EDIT PLATE");
	UPROPERTY(EditAnywhere, Category = "Texts") FText GarageTitleText = NSLOCTEXT("Garage", "GarageTitle", "GARAGE");
	/** Car of CarsData shown at start; its name / class / rating replace the Start texts below. */
	UPROPERTY(EditAnywhere, Category = "Start Values", meta = (ClampMin = "0")) int32 StartCarIndex = 0;
	/** "{0} / YOUR CURRENT BUILD" ({0} = 01, 02, ...). */
	UPROPERTY(EditAnywhere, Category = "Texts") FText BuildIndexFormat = NSLOCTEXT("Garage", "BuildIdxFormat", "{0} / YOUR CURRENT BUILD");
	UPROPERTY(EditAnywhere, Category = "Start Values") FText StartBuildIndex = INVTEXT("01 / YOUR CURRENT BUILD");
	UPROPERTY(EditAnywhere, Category = "Start Values") FText StartCarName = INVTEXT("LADA PRIORA");
	UPROPERTY(EditAnywhere, Category = "Start Values") FText StartCarClass = INVTEXT("STARTER / CLASS D");
	UPROPERTY(EditAnywhere, Category = "Start Values") FText StartCountry = INVTEXT("RUS");
	UPROPERTY(EditAnywhere, Category = "Start Values") FText StartRating = INVTEXT("D 100");
	UPROPERTY(EditAnywhere, Category = "Start Values") FText StartPlateNumber = INVTEXT("68 SF 569");
	UPROPERTY(EditAnywhere, Category = "Start Values") FText StartPlateCountryCode = INVTEXT("AM");

	// --- Values
	UPROPERTY(EditAnywhere, Category = "Texts") FText ExitGarageFormat = NSLOCTEXT("Garage", "ExitGarage", "{0} / Exit Garage");
	UPROPERTY(EditAnywhere, Category = "Start Values") int32 StartMoney = 490272;
	UPROPERTY(EditAnywhere, Category = "Start Values") float StartReputation = 1.47f;
	UPROPERTY(EditAnywhere, Category = "Start Values") int32 StartFollowers = 50;
	UPROPERTY(EditAnywhere, Category = "Start Values") int32 RepairPrice = 1800;
	UPROPERTY(EditAnywhere, Category = "Start Values", meta = (ClampMin = "0", ClampMax = "1")) float StartRepairPercent = 0.92f;
	UPROPERTY(EditAnywhere, Category = "Start Values") int32 CarWashPrice = 250;
	UPROPERTY(EditAnywhere, Category = "Start Values", meta = (ClampMin = "0", ClampMax = "1")) float StartCarWashPercent = 0.64f;
	// Names passed to OnMenuAction.
	UPROPERTY(EditAnywhere, Category = "Menu Actions") FName ExitGarageActionName = TEXT("ExitGarage");
	UPROPERTY(EditAnywhere, Category = "Menu Actions") FName RideActionName = TEXT("Ride");
	UPROPERTY(EditAnywhere, Category = "Menu Actions") FName SwapCarActionName = TEXT("SwapCar");
	UPROPERTY(EditAnywhere, Category = "Menu Actions") FName CustomizeActionName = TEXT("Customize");
	UPROPERTY(EditAnywhere, Category = "Menu Actions") FName SellCarActionName = TEXT("SellCar");
	UPROPERTY(EditAnywhere, Category = "Menu Actions") FName RepairActionName = TEXT("Repair");
	UPROPERTY(EditAnywhere, Category = "Menu Actions") FName CarWashActionName = TEXT("CarWash");

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText RideText = NSLOCTEXT("Garage", "Ride", "RIDE");
	UPROPERTY(EditAnywhere, Category = "Texts") FText SwapCarText = NSLOCTEXT("Garage", "SwapCar", "SWAP CAR");
	UPROPERTY(EditAnywhere, Category = "Texts") FText CustomizeText = NSLOCTEXT("Garage", "Customize", "CUSTOMIZE");
	UPROPERTY(EditAnywhere, Category = "Texts") FText SellCarText = NSLOCTEXT("Garage", "SellCar", "SELL CAR");
	UPROPERTY(EditAnywhere, Category = "Texts") FText RepairText = NSLOCTEXT("Garage", "Repair", "REPAIR");
	UPROPERTY(EditAnywhere, Category = "Texts") FText RepairSubText = NSLOCTEXT("Garage", "RepairSub", "Health (HP)");
	UPROPERTY(EditAnywhere, Category = "Texts") FText CarWashText = NSLOCTEXT("Garage", "CarWash", "CAR WASH");
	UPROPERTY(EditAnywhere, Category = "Texts") FText CarWashSubText = NSLOCTEXT("Garage", "CarWashSub", "Cleanliness");
	UPROPERTY(EditAnywhere, Category = "Texts") FText SelectCharacterText = NSLOCTEXT("Garage", "SelectCharacter", "Select character");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ChangeText = NSLOCTEXT("Garage", "Change", "Change");
	UPROPERTY(EditAnywhere, Category = "Texts") FText SavePlateText = NSLOCTEXT("Garage", "SavePlate", "Save");
	UPROPERTY(EditAnywhere, Category = "Texts") FText CancelPlateText = NSLOCTEXT("Garage", "CancelPlate", "Cancel");
};
