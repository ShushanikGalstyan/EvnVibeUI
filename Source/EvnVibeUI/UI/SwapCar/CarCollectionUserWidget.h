#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/DataTable.h"
#include "TabButtonBase.h"
#include "CarCardButtonBase.h"
#include "CarInfo.h"
#include "CarCollectionUserWidget.generated.h"

class UTextBlock;
class UPanelWidget;
class UScrollBox;
class UCarDataAsset;
class UKeyHintUserWidget;
class UCarCardButtonBase;

/**
 * Reusable bottom block: ALL / CLASSIC tabs, "YOUR COLLECTION / N CARS", scrollable car cards, key hints footer.
 * Reads cars from CarsData. The first visible card is always selected; only one card is selected at a time.
 * The owner screen listens to OnCarSelected / OnCarConfirmed and calls Browse() for A / D.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UCarCollectionUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Selected card changed. Param: index in CarsData->Cars. */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnCarIndexEvent, int32);
	FOnCarIndexEvent OnCarSelected;
	/** The already selected card was clicked again. */
	FOnCarIndexEvent OnCarConfirmed;

	/** nullptr if CarsData is not set / index out of range. */
	const FCarInfo* GetCarAt(int32 CarIndex) const;
	UFUNCTION(BlueprintPure) int32 GetCarCount() const;
	UFUNCTION(BlueprintPure) int32 GetSelectedIndex() const { return SelectedIndex; }
	const FCarInfo* GetSelectedCar() const { return GetCarAt(SelectedIndex); }
	UFUNCTION(BlueprintPure) UCarCardButtonBase* GetSelectedCard() const;

	/** Card top line mode (rating / sell price). Rebuilds the cards if it changed. */
	UFUNCTION(BlueprintCallable) void SetCardTopText(ECarCardTopText InTopText);

	/** Rebuilds the cards for InFilter and selects the first one. */
	UFUNCTION(BlueprintCallable) void SetFilter(ESwapCarFilter InFilter);
	UFUNCTION(BlueprintCallable) void SelectCar(int32 CarIndex);
	/** Removes a car from this collection (runtime copy only, DA_Cars is never modified) and rebuilds the cards. */
	UFUNCTION(BlueprintCallable) void RemoveCar(int32 CarIndex);

	/** -1 / +1: previous / next visible card (wraps around). */
	UFUNCTION(BlueprintCallable) void Browse(int32 Direction);

	/** Fills "[E]" / "[ESC]" in the footer from input action rows. */
	UFUNCTION(BlueprintCallable) void SetKeyActions(const FDataTableRowHandle& InSelectAction, const FDataTableRowHandle& InBackAction);

	/** Texts next to the footer keys, set by the owner screen ("Equip selected car" / "Review sale", "Back", "Browse cars"). */
	UFUNCTION(BlueprintCallable) void SetKeyTexts(const FText& InSelectText, const FText& InBackText, const FText& InBrowseText);

protected:
	virtual void NativePreConstruct() override;
	/** Writes the texts below into the child widgets. */
	void ApplyLabels();
	virtual void NativeOnInitialized() override;

	void RebuildCards();
	/** Car indices shown with the current filter. */
	void UpdateVisibleIndices();
	/** Creates the card for one car and adds it to PanelCards. */
	void AddCard(int32 CarIndex);
	void UpdateCountText();

	/** DA_Cars: the player's collection. */
	UPROPERTY(EditAnywhere, Category = "Collection") TObjectPtr<UCarDataAsset> CarsData;
	/** WBP_CarCard spawned into PanelCards for every visible car. */
	UPROPERTY(EditAnywhere, Category = "Collection") TSubclassOf<UCarCardButtonBase> CardClass;
	/** Card top line: rating (Swap Car) or "$18,000 / SELL" (Sell Car). Set per instance. */
	UPROPERTY(EditAnywhere, Category = "Collection") ECarCardTopText CardTopText = ECarCardTopText::Rating;

	/** Runtime copy of CarsData->Cars (filled on first use). Selling removes cars from here, not from the asset. */
	UPROPERTY(Transient) TArray<FCarInfo> OwnedCars;
	bool bOwnedCarsFilled = false;
	void FillOwnedCars();

	ESwapCarFilter Filter = ESwapCarFilter::All;
	int32 SelectedIndex = INDEX_NONE; // index in OwnedCars
	TArray<int32> VisibleIndices;     // CarsData->Cars indices shown with the current filter (card order)

	UPROPERTY(Transient) TArray<TObjectPtr<UCarCardButtonBase>> Cards;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTabButtonBase> AllTabButtonBase;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTabButtonBase> ClassicTabButtonBase;

	/** "6 CARS" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextCollectionCount;
	/** Horizontal box the cards are spawned into. */
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UPanelWidget> PanelCards;
	/** Horizontal ScrollBox around PanelCards: scrolls to the selected card. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UScrollBox> ScrollBoxCards;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> EquipKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> BackKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> BrowseKey;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText CountFormat = NSLOCTEXT("CarCollection", "Count", "{0} CARS");

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText AllTabText = NSLOCTEXT("CarCollection", "AllTab", "ALL");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ClassicTabText = NSLOCTEXT("CarCollection", "ClassicTab", "Classic");
};
