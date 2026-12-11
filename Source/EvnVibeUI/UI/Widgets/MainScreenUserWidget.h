#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "MainScreenUserWidget.generated.h"

class UWidgetSwitcher;
class UGarageUserWidget;
class USwapCarUserWidget;
class USellCarUserWidget;
class UCustomizeUserWidget;

/**
 * Root screen added to the viewport.
 * WidgetSwitcherScreens: index 0 = Garage, index 1 = Swap Car, index 2 = Sell Car, index 3 = Customize.
 * Garage "SWAP CAR" / "SELL CAR" (2nd press) -> index 1 / 2; ESC there -> back to index 0.
 * Only the visible screen is activated, so only its input (E / ESC / ...) works.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UMainScreenUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void ShowGarage();
	UFUNCTION(BlueprintCallable) void ShowSwapCar();
	UFUNCTION(BlueprintCallable) void ShowSellCar();
	UFUNCTION(BlueprintCallable) void ShowCustomize();

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** SetVMs from the Garage, then ShowScreen(Index). */
	template <typename TScreen> void ShowWithGarageVMs(TScreen* Screen, int32 Index);
	void ShowScreen(int32 Index);


	UPROPERTY(meta = (BindWidget)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherScreens;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UGarageUserWidget> Garage;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<USwapCarUserWidget> SwapCar;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<USellCarUserWidget> SellCar;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCustomizeUserWidget> Customize;

	/** Screen widget for a switcher index (nullptr if missing). */
	UCommonActivatableWidget* GetScreen(int32 Index) const;

	// --- Indices in WidgetSwitcherScreens
	UPROPERTY(EditAnywhere, Category = "Screens", meta = (ClampMin = "0")) int32 GarageIndex = 0;
	UPROPERTY(EditAnywhere, Category = "Screens", meta = (ClampMin = "0")) int32 SwapCarIndex = 1;
	UPROPERTY(EditAnywhere, Category = "Screens", meta = (ClampMin = "0")) int32 SellCarIndex = 2;
	UPROPERTY(EditAnywhere, Category = "Screens", meta = (ClampMin = "0")) int32 CustomizeIndex = 3;
};
