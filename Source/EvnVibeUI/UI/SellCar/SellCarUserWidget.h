#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Engine/DataTable.h"
#include "Input/UIActionBindingHandle.h"
#include "SellCarUserWidget.generated.h"

class UGarageVM;
struct FCarInfo;
class UGlobalHeaderUserWidget;
class UCarInfoUserWidget;
class UCarCollectionUserWidget;

/**
 * SELL CAR screen: header, right info panel ("01 / SELECTED VEHICLE"), car collection with sell prices.
 * E = review sale of the selected car, ESC = back, A / D = browse cars.
 */
UCLASS(Abstract)
class EVNVIBEUI_API USellCarUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Header stats (money / reputation / followers). Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void SetVM(UGarageVM* InGarageVM);

	/** E / second click on the selected card. Param: index in DA_Cars. (Sale confirmation popup comes later.) */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnReviewSale, int32);
	FOnReviewSale OnReviewSale;

	DECLARE_MULTICAST_DELEGATE(FOnSellCarClosed);
	FOnSellCarClosed OnClosed;

protected:
	virtual void NativePreConstruct() override;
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
	void ReviewSale();

	void HandleBrowseLeftAction();
	void HandleBrowseRightAction();

	// --- Input (rows in DT_CommonInputActions)
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle SelectAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BackAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BrowseLeftAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BrowseRightAction;

	TArray<FUIActionBindingHandle> ActionHandles;

	UPROPERTY(Transient) TObjectPtr<UGarageVM> GarageVM;

	// --- Widgets
	/** Title + MONEY / REPUTATION / FOLLOWERS (WBP_GlobalHeader). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UGlobalHeaderUserWidget> GlobalHeader;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UCarInfoUserWidget> CarInfo;
	/** Tabs + cards + footer (WBP_CarCollection, CardTopText = SellPrice). Found by class, not by name. */
	UPROPERTY(Transient) TObjectPtr<UCarCollectionUserWidget> CarCollection;
};
