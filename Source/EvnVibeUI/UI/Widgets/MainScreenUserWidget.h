#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "MainScreenUserWidget.generated.h"

class UWidgetSwitcher;
class UGarageUserWidget;
class USwapCarUserWidget;

/**
 * Root screen added to the viewport.
 * WidgetSwitcherScreens: index 0 = Garage, index 1 = Swap Car.
 * Garage "SWAP CAR" -> index 1; Swap Car ESC -> back to index 0.
 * Only the visible screen is activated, so only its input (E / ESC / ...) works.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UMainScreenUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void ShowGarage();
	UFUNCTION(BlueprintCallable) void ShowSwapCar();

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** Garage / Swap Car are found by class inside the switcher (any instance name). */
	void ResolveScreens();
	void ShowScreen(int32 Index);

	static constexpr int32 GarageIndex  = 0;
	static constexpr int32 SwapCarIndex = 1;

	UPROPERTY(meta = (BindWidget)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherScreens;

	UPROPERTY(Transient) TObjectPtr<UGarageUserWidget> Garage;
	UPROPERTY(Transient) TObjectPtr<USwapCarUserWidget> SwapCar;
};
