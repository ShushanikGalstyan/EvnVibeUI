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

	/** Garage / Swap Car are found by class inside the switcher (any instance name). */
	void ResolveScreens();
	void ShowScreen(int32 Index);

	static constexpr int32 GarageIndex  = 0;
	static constexpr int32 SwapCarIndex = 1;
	static constexpr int32 SellCarIndex = 2;
	static constexpr int32 CustomizeIndex = 3;

	UPROPERTY(meta = (BindWidget)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherScreens;

	UPROPERTY(Transient) TObjectPtr<UGarageUserWidget> Garage;
	UPROPERTY(Transient) TObjectPtr<USwapCarUserWidget> SwapCar;
	UPROPERTY(Transient) TObjectPtr<USellCarUserWidget> SellCar;
	UPROPERTY(Transient) TObjectPtr<UCustomizeUserWidget> Customize;

	/** Screen widget for a switcher index (nullptr if missing). */
	UCommonActivatableWidget* GetScreen(int32 Index) const;
};
