#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Engine/DataTable.h"
#include "Input/UIActionBindingHandle.h"
#include "SellCarUserWidget.generated.h"

class UGarageVM;
class UCarBuildVM;
class USellConfirmPopupUserWidget;
class UKeepLastVehiclePopupUserWidget;
struct FCarInfo;
class UGlobalHeaderUserWidget;
class UCarInfoUserWidget;
class UCarCollectionUserWidget;
class UTextBlock;
class UWidgetAnimation;

/**
 * SELL CAR screen: header, right info panel ("01 / SELECTED VEHICLE"), car collection with sell prices.
 * E = review sale of the selected car, ESC = back, A / D = browse cars.
 */
UCLASS(Abstract)
class EVNVIBEUI_API USellCarUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Header stats + money for the sale; CarBuildVM = active car name in the sell popup. Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM);

	/** Sale confirmed in the popup. Param: the sold car (already removed from the collection, money added). */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnCarSold, const FCarInfo&);
	FOnCarSold OnCarSold;

	DECLARE_MULTICAST_DELEGATE(FOnSellCarClosed);
	FOnSellCarClosed OnClosed;

protected:
	virtual void NativePreConstruct() override;
	/** Writes the texts below into the child widgets. */
	void ApplyLabels();
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** Finds the first UCarCollectionUserWidget in the tree (any instance name). */
	void ResolveCollection();
	/** "[E] Review sale  [ESC] Back  [A / D] Browse cars" */
	void ApplyKeyTexts();
	void HandleCarSelected(int32 CarIndex);
	/** E / second click: opens the sell confirmation popup for the selected car. */
	void ReviewSale();
	void SellSelected();
	/** Popup closed -> focus back on the selected card. */
	void FocusSelectedCard();
	bool IsPopupOpen() const;
	/** Cars in the collection that can be driven. */
	int32 GetUsableVehicleCount() const;
	void HandleSelectAction();

	/** A / D: Dir = -1 / +1 */
	void HandleBrowse(int32 Dir);

	// --- Input (rows in DT_CommonInputActions)
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle SelectAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BackAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BrowseLeftAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BrowseRightAction;

	TArray<FUIActionBindingHandle> ActionHandles;

	UPROPERTY(Transient) TObjectPtr<UGarageVM> GarageVM;
	UPROPERTY(Transient) TObjectPtr<UCarBuildVM> CarBuildVM;

	// --- Widgets
	/** Title + MONEY / REPUTATION / FOLLOWERS (WBP_GlobalHeader). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UGlobalHeaderUserWidget> GlobalHeader;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UCarInfoUserWidget> CarInfo;
	/** Tabs + cards + footer (WBP_CarCollection). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarCollectionUserWidget> CarCollection;
	/** "SELL BMW 3 SERIES (E46)?" popup (WBP_SellConfirm). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<USellConfirmPopupUserWidget> SellConfirm;
	/** "KEEP YOUR LAST VEHICLE" popup (WBP_KeepLastVehicle): shown instead of SellConfirm with <= 1 usable car. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeepLastVehiclePopupUserWidget> KeepLastVehicle;
	/** "VEHICLE SOLD" toast text: "BMW 3 Series removed. +$42,000 received. Autosaved." */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextInfo;
	/** Toast animation, restarted on every sale. */
	UPROPERTY(Transient, meta = (BindWidgetAnimOptional)) TObjectPtr<UWidgetAnimation> PlayVehicleSoldAnim;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText SelectHintText = NSLOCTEXT("SellCar", "KeyReview", "Review sale");
	UPROPERTY(EditAnywhere, Category = "Texts") FText BackHintText = NSLOCTEXT("SellCar", "KeyBack", "Back");
	UPROPERTY(EditAnywhere, Category = "Texts") FText BrowseHintText = NSLOCTEXT("SellCar", "KeyBrowse", "Browse cars");
	UPROPERTY(EditAnywhere, Category = "Texts") FText SelectedHeaderFormat = NSLOCTEXT("SellCar", "Selected", "{0} / SELECTED VEHICLE");
	UPROPERTY(EditAnywhere, Category = "Texts") FText SoldInfoFormat = NSLOCTEXT("SellCar", "SoldInfo", "{0} removed. +{1} received. Autosaved.");

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText TitleText = NSLOCTEXT("SellCar", "Title", "SELL CAR");
};
