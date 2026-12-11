#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Engine/DataTable.h"
#include "Input/UIActionBindingHandle.h"
#include "SwapCarUserWidget.generated.h"

class UGarageVM;
class UCarBuildVM;
struct FCarInfo;
class UGlobalHeaderUserWidget;
class UCarInfoUserWidget;
class UCarCollectionUserWidget;
class UCarDamagedUserWidget;

/**
 * SWAP CAR screen: header, right info panel, car collection (tabs + cards + footer).
 * E = equip selected car, ESC = back, A / D = browse cars.
 */
UCLASS(Abstract)
class EVNVIBEUI_API USwapCarUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Header stats + equipped car is written back into CarBuildVM. Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM);

	/** nullptr if the collection has no data / index out of range. */
	const FCarInfo* GetEquippedCar() const;

	/** Param: index in DA_Cars. */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnCarEquipped, int32);
	FOnCarEquipped OnCarEquipped;

	DECLARE_MULTICAST_DELEGATE(FOnSwapCarClosed);
	FOnSwapCarClosed OnClosed;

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
	/** "[E] Equip selected car  [ESC] Back  [A / D] Browse cars" */
	void ApplyKeyTexts();
	void HandleCarSelected(int32 CarIndex);
	void EquipSelected();
	void WriteEquippedToVM();

	void HandleSelectAction() { EquipSelected(); }
	/** A / D: Dir = -1 / +1 */
	void HandleBrowse(int32 Dir);

	/** Index in DA_Cars of the equipped car. */
	UPROPERTY(EditAnywhere, Category = "Swap Car") int32 EquippedIndex = 0;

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
	/** Tabs + cards + footer (WBP_CarCollection). Found by class, not by name:
	    a name bind would also accept a plain panel called "CarCollection" and crash. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarCollectionUserWidget> CarCollection;
	/** Damaged owned cars list (WBP_CarDamage). Found by class, not by name. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarDamagedUserWidget> CarDamage;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText SelectHintText = NSLOCTEXT("SwapCar", "KeyEquip", "Equip selected car");
	UPROPERTY(EditAnywhere, Category = "Texts") FText BackHintText = NSLOCTEXT("SwapCar", "KeyBack", "Back");
	UPROPERTY(EditAnywhere, Category = "Texts") FText BrowseHintText = NSLOCTEXT("SwapCar", "KeyBrowse", "Browse cars");
	UPROPERTY(EditAnywhere, Category = "Texts") FText BuildIndexFormat = NSLOCTEXT("SwapCar", "BuildIdx", "{0} / YOUR CURRENT BUILD");

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText TitleText = NSLOCTEXT("SwapCar", "Title", "SWAP CAR");
};
