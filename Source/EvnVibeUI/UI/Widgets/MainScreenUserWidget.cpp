#include "MainScreenUserWidget.h"
#include "UI/Widgets/GarageUserWidget.h"
#include "UI/SwapCar/SwapCarUserWidget.h"
#include "UI/SellCar/SellCarUserWidget.h"
#include "UI/Customize/CustomizeUserWidget.h"
#include "UI/Common/UIDebug.h"
#include "Components/WidgetSwitcher.h"

UCommonActivatableWidget* UMainScreenUserWidget::GetScreen(int32 Index) const
{
	if (Index == GarageIndex)    { return Garage; }
	if (Index == SwapCarIndex)   { return SwapCar; }
	if (Index == SellCarIndex)   { return SellCar; }
	if (Index == CustomizeIndex) { return Customize; }
	return nullptr;
}

void UMainScreenUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(Garage))
	{
		Garage->OnSwapCarRequested.AddUObject(this, &ThisClass::ShowSwapCar);
		Garage->OnSellCarRequested.AddUObject(this, &ThisClass::ShowSellCar);
		Garage->OnCustomizeRequested.AddUObject(this, &ThisClass::ShowCustomize);
	}
	if (IsValid(SwapCar)) { SwapCar->OnClosed.AddUObject(this, &ThisClass::ShowGarage); }
	if (IsValid(SellCar)) { SellCar->OnClosed.AddUObject(this, &ThisClass::ShowGarage); }
	if (IsValid(Customize)) { Customize->OnClosed.AddUObject(this, &ThisClass::ShowGarage); }

	if (!IsValid(Garage) || !IsValid(SwapCar) || !IsValid(SellCar) || !IsValid(Customize))
	{
		UIPrint(TEXT("MainScreen: Garage / SwapCar / SellCar / Customize not bound in WBP_MainScreen"), FColor::Red);
	}
}

void UMainScreenUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	ShowGarage(); // always starts on the Garage
}

UWidget* UMainScreenUserWidget::NativeGetDesiredFocusTarget() const
{
	const UCommonActivatableWidget* Active = IsValid(WidgetSwitcherScreens) ? GetScreen(WidgetSwitcherScreens->GetActiveWidgetIndex()) : nullptr;
	return IsValid(Active) ? Active->GetDesiredFocusTarget() : nullptr;
}

void UMainScreenUserWidget::ShowGarage()
{
	ShowScreen(GarageIndex);
}

template <typename TScreen>
void UMainScreenUserWidget::ShowWithGarageVMs(TScreen* Screen, int32 Index)
{
	// The screen shows the Garage's money / stats and writes into the Garage's build VM.
	if (IsValid(Screen) && IsValid(Garage)) { Screen->SetVMs(Garage->GetGarageVM(), Garage->GetCarBuildVM()); }
	ShowScreen(Index);
}

void UMainScreenUserWidget::ShowSwapCar()   { ShowWithGarageVMs(SwapCar.Get(), SwapCarIndex); }
void UMainScreenUserWidget::ShowSellCar()   { ShowWithGarageVMs(SellCar.Get(), SellCarIndex); }
void UMainScreenUserWidget::ShowCustomize() { ShowWithGarageVMs(Customize.Get(), CustomizeIndex); }

void UMainScreenUserWidget::ShowScreen(int32 Index)
{
	if (IsValid(WidgetSwitcherScreens)) { WidgetSwitcherScreens->SetActiveWidgetIndex(Index); }

	// Deactivate every hidden screen first so its input bindings stop, then activate the visible one.
	for (const int32 i : { GarageIndex, SwapCarIndex, SellCarIndex, CustomizeIndex })
	{
		UCommonActivatableWidget* Screen = GetScreen(i);
		if (i != Index && IsValid(Screen) && Screen->IsActivated()) { Screen->DeactivateWidget(); }
	}

	if (UCommonActivatableWidget* Show = GetScreen(Index))
	{
		Show->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		if (!Show->IsActivated()) { Show->ActivateWidget(); }
		if (UWidget* Focus = Show->GetDesiredFocusTarget()) { Focus->SetFocus(); }
	}
}
