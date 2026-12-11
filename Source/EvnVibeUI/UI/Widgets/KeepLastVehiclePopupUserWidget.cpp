#include "KeepLastVehiclePopupUserWidget.h"
#include "UI/Widgets/CancelButtonBase.h"
#include "UI/Widgets/ConfirmButtonBase.h"
#include "UI/Common/UIDebug.h"
#include "Components/TextBlock.h"
#include "Engine/DataTable.h"

void UKeepLastVehiclePopupUserWidget::SetUsableVehicleCount(int32 InCount)
{
	if (IsValid(TextUsableCount)) { TextUsableCount->SetText(FText::AsNumber(InCount)); }
}

void UKeepLastVehiclePopupUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
	if (IsValid(TextSellingStatus)) { TextSellingStatus->SetText(SellingStatus); }
}

void UKeepLastVehiclePopupUserWidget::ApplyLabels()
{
	if (IsValid(CancelButtonBase)) { CancelButtonBase->SetLabel(CancelText); }
	if (IsValid(ConfirmButtonBase)) { ConfirmButtonBase->SetLabel(ConfirmText); }
}

void UKeepLastVehiclePopupUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true; // ESC closes the popup

	if (IsValid(CancelButtonBase)) { CancelButtonBase->OnClicked().AddUObject(this, &ThisClass::Cancel); }
	if (IsValid(ConfirmButtonBase))
	{
		ConfirmButtonBase->ClearPrice();
		ConfirmButtonBase->SetIsInteractionEnabled(false); // selling is unavailable
	}
}

void UKeepLastVehiclePopupUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UKeepLastVehiclePopupUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool UKeepLastVehiclePopupUserWidget::NativeOnHandleBackAction()
{
	Cancel();
	return true;
}

UWidget* UKeepLastVehiclePopupUserWidget::NativeGetDesiredFocusTarget() const
{
	return CancelButtonBase;
}

void UKeepLastVehiclePopupUserWidget::Cancel()
{
	if (!IsActivated()) { return; }
	UIPrint(TEXT("Keep last vehicle popup: back"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
}
