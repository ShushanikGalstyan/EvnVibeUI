#include "MainScreenUserWidget.h"
#include "UI/Widgets/GarageUserWidget.h"
#include "UI/SwapCar/SwapCarUserWidget.h"
#include "UI/Common/UIDebug.h"
#include "Components/WidgetSwitcher.h"

void UMainScreenUserWidget::ResolveScreens()
{
	if (!IsValid(WidgetSwitcherScreens)) return;
	for (UWidget* Child : WidgetSwitcherScreens->GetAllChildren())
	{
		if (!Garage)  Garage  = Cast<UGarageUserWidget>(Child);
		if (!SwapCar) SwapCar = Cast<USwapCarUserWidget>(Child);
	}
}

void UMainScreenUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	ResolveScreens();

	if (IsValid(Garage))
	{
		Garage->OnSwapCarRequested.AddUObject(this, &ThisClass::ShowSwapCar);
	}
	if (IsValid(SwapCar))
	{
		SwapCar->OnClosed.AddUObject(this, &ThisClass::ShowGarage);
	}
	if (!IsValid(Garage) || !IsValid(SwapCar))
	{
		UIPrint(TEXT("MainScreen: Garage or SwapCar is missing in WidgetSwitcherScreens"), FColor::Red);
	}
}

void UMainScreenUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	ShowGarage(); // always starts on the Garage
}

UWidget* UMainScreenUserWidget::NativeGetDesiredFocusTarget() const
{
	UCommonActivatableWidget* Active = IsValid(SwapCar) && SwapCar->IsActivated() ? static_cast<UCommonActivatableWidget*>(SwapCar) : static_cast<UCommonActivatableWidget*>(Garage);
	return IsValid(Active) ? Active->GetDesiredFocusTarget() : nullptr;
}

void UMainScreenUserWidget::ShowGarage()
{
	ShowScreen(GarageIndex);
}

void UMainScreenUserWidget::ShowSwapCar()
{
	// Swap Car shows the Garage's money / stats and writes the equipped car into the Garage's build VM.
	if (IsValid(SwapCar) && IsValid(Garage))
	{
		SwapCar->SetVMs(Garage->GetGarageVM(), Garage->GetCarBuildVM());
	}
	ShowScreen(SwapCarIndex);
}

void UMainScreenUserWidget::ShowScreen(int32 Index)
{
	if (IsValid(WidgetSwitcherScreens)) WidgetSwitcherScreens->SetActiveWidgetIndex(Index);

	// Deactivate the hidden screen first so its input bindings stop, then activate the visible one.
	UCommonActivatableWidget* Hide = Index == GarageIndex ? static_cast<UCommonActivatableWidget*>(SwapCar) : static_cast<UCommonActivatableWidget*>(Garage);
	UCommonActivatableWidget* Show = Index == GarageIndex ? static_cast<UCommonActivatableWidget*>(Garage) : static_cast<UCommonActivatableWidget*>(SwapCar);

	if (IsValid(Hide) && Hide->IsActivated()) Hide->DeactivateWidget();
	if (IsValid(Show))
	{
		Show->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		if (!Show->IsActivated()) Show->ActivateWidget();
		if (UWidget* Focus = Show->GetDesiredFocusTarget()) Focus->SetFocus();
	}
}
