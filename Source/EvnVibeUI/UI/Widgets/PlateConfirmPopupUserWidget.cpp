#include "PlateConfirmPopupUserWidget.h"
#include "UI/Widgets/CancelButtonBase.h"
#include "UI/Widgets/ConfirmButtonBase.h"
#include "UI/Common/EvnFormat.h"
#include "UI/Common/UIDebug.h"
#include "Components/TextBlock.h"

void UPlateConfirmPopupUserWidget::Setup(const FText& InVehicle, const FText& InPlate, int64 InMoney)
{
	bCanAfford = InMoney >= Price;
	if (IsValid(TextVehicle))    { TextVehicle->SetText(InVehicle); }
	if (IsValid(TextNewPlate))   { TextNewPlate->SetText(InPlate); }
	if (IsValid(TextCost))       { TextCost->SetText(FText::FromString(EvnFormat::Money(Price))); }
	if (IsValid(TextMoneyAfter)) { TextMoneyAfter->SetText(FText::FromString(EvnFormat::Money(InMoney - Price))); }
	if (IsValid(ConfirmButtonBase))
	{
		ConfirmButtonBase->SetPrice(Price);
		ConfirmButtonBase->SetIsEnabled(bCanAfford);
	}
}

void UPlateConfirmPopupUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
}

void UPlateConfirmPopupUserWidget::ApplyLabels()
{
	if (IsValid(CancelButtonBase)) { CancelButtonBase->SetLabel(CancelText); }
	if (IsValid(ConfirmButtonBase)) { ConfirmButtonBase->SetLabel(ConfirmText); }
}

void UPlateConfirmPopupUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true; // ESC closes the popup
	SetIsFocusable(true);
	SetVisibility(ESlateVisibility::Collapsed); // hidden until Save is pressed

	if (IsValid(CancelButtonBase))  { CancelButtonBase->OnClicked().AddUObject(this, &ThisClass::Cancel); }
	if (IsValid(ConfirmButtonBase)) { ConfirmButtonBase->OnClicked().AddUObject(this, &ThisClass::Confirm); }
}

void UPlateConfirmPopupUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UPlateConfirmPopupUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool UPlateConfirmPopupUserWidget::NativeOnHandleBackAction()
{
	Cancel();
	return true;
}

UWidget* UPlateConfirmPopupUserWidget::NativeGetDesiredFocusTarget() const
{
	// Not the Save button: a focused button is clicked by Enter / Space.
	return const_cast<ThisClass*>(this);
}

void UPlateConfirmPopupUserWidget::Confirm()
{
	if (!IsActivated()) { return; }
	if (!bCanAfford)
	{
		UIPrint(TEXT("Plate popup: not enough money"), FColor::Red);
		return;
	}
	DeactivateWidget();
	OnConfirmed.Broadcast();
}

void UPlateConfirmPopupUserWidget::Cancel()
{
	if (!IsActivated()) { return; }
	UIPrint(TEXT("Plate popup: cancel"), FColor::Orange);
	DeactivateWidget();
}
