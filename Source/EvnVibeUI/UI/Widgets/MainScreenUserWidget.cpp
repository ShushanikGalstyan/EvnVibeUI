#include "MainScreenUserWidget.h"
#include "UI/Widgets/GarageUserWidget.h"
#include "UI/SwapCar/SwapCarUserWidget.h"
#include "UI/SellCar/SellCarUserWidget.h"
#include "UI/Customize/CustomizeUserWidget.h"
#include "UI/Common/UIDebug.h"
#include "Components/WidgetSwitcher.h"

void UMainScreenUserWidget::ResolveScreens()
{
	if (!IsValid(WidgetSwitcherScreens)) return;
	for (UWidget* Child : WidgetSwitcherScreens->GetAllChildren())
	{
		if (!Garage)  Garage  = Cast<UGarageUserWidget>(Child);
		if (!SwapCar) SwapCar = Cast<USwapCarUserWidget>(Child);
		if (!SellCar) SellCar = Cast<USellCarUserWidget>(Child);
		if (!Customize) Customize = Cast<UCustomizeUserWidget>(Child);
	}
}

UCommonActivatableWidget* UMainScreenUserWidget::GetScreen(int32 Index) const
{
	switch (Index)
	{
	case GarageIndex:  return Garage;
	case SwapCarIndex: return SwapCar;
	case SellCarIndex: return SellCar;
	case CustomizeIndex: return Customize;
	default:           return nullptr;
	}
}

void UMainScreenUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	ResolveScreens();

	if (IsValid(Garage))
	{
		Garage->OnSwapCarRequested.AddUObject(this, &ThisClass::ShowSwapCar);
		Garage->OnSellCarRequested.AddUObject(this, &ThisClass::ShowSellCar);
		Garage->OnCustomizeRequested.AddUObject(this, &ThisClass::ShowCustomize);
	}
	if (IsValid(SwapCar)) SwapCar->OnClosed.AddUObject(this, &ThisClass::ShowGarage);
	if (IsValid(SellCar)) SellCar->OnClosed.AddUObject(this, &ThisClass::ShowGarage);
	if (IsValid(Customize)) Customize->OnClosed.AddUObject(this, &ThisClass::ShowGarage);

	if (!IsValid(Garage) || !IsValid(SwapCar) || !IsValid(SellCar))
	{
		UIPrint(TEXT("MainScreen: Garage / SwapCar / SellCar missing in WidgetSwitcherScreens"), FColor::Red);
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

void UMainScreenUserWidget::ShowSwapCar()
{
	// Swap Car shows the Garage's money / stats and writes the equipped car into the Garage's build VM.
	if (IsValid(SwapCar) && IsValid(Garage)) SwapCar->SetVMs(Garage->GetGarageVM(), Garage->GetCarBuildVM());
	ShowScreen(SwapCarIndex);
}

void UMainScreenUserWidget::ShowSellCar()
{
	if (IsValid(SellCar) && IsValid(Garage)) SellCar->SetVMs(Garage->GetGarageVM(), Garage->GetCarBuildVM());
	ShowScreen(SellCarIndex);
}

void UMainScreenUserWidget::ShowCustomize()
{
	if (!IsValid(Customize)) { UIPrint(TEXT("MainScreen: Customize missing in WidgetSwitcherScreens (index 3)"), FColor::Red); return; }
	if (IsValid(Garage)) Customize->SetVMs(Garage->GetGarageVM(), Garage->GetCarBuildVM());
	ShowScreen(CustomizeIndex);
}

void UMainScreenUserWidget::ShowScreen(int32 Index)
{
	if (IsValid(WidgetSwitcherScreens)) WidgetSwitcherScreens->SetActiveWidgetIndex(Index);

	// Deactivate every hidden screen first so its input bindings stop, then activate the visible one.
	for (int32 i = GarageIndex; i <= CustomizeIndex; ++i)
	{
		UCommonActivatableWidget* Screen = GetScreen(i);
		if (i != Index && IsValid(Screen) && Screen->IsActivated()) Screen->DeactivateWidget();
	}

	if (UCommonActivatableWidget* Show = GetScreen(Index))
	{
		Show->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		if (!Show->IsActivated()) Show->ActivateWidget();
		if (UWidget* Focus = Show->GetDesiredFocusTarget()) Focus->SetFocus();
	}
}
