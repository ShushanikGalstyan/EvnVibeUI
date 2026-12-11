#include "RepairPopupUserWidget.h"
#include "UI/Widgets/CancelButtonBase.h"
#include "UI/Widgets/ConfirmButtonBase.h"
#include "UI/VMs/GarageVM.h"
#include "UI/VMs/ServiceVM.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Common/EvnFormat.h"
#include "UI/Common/EvnMVVM.h"
#include "UI/Common/UIDebug.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/DataTable.h"

#define LOCTEXT_NAMESPACE "RepairPopup"

void URepairPopupUserWidget::SetVMs(UGarageVM* InGarageVM, UServiceVM* InServiceVM, UCarBuildVM* InCarBuildVM)
{
	UnbindVMs();
	GarageVM   = InGarageVM;
	ServiceVM  = InServiceVM;
	CarBuildVM = InCarBuildVM;

	// Any VM change (car name, money, price, percent) refreshes the popup.
	for (UMVVMViewModelBase* VM : TArray<UMVVMViewModelBase*>{ GarageVM, ServiceVM })
	{
		if (IsValid(VM)) { EvnMVVM::BindAll(VM, this, [this]() { Refresh(); }); }
	}
	if (IsValid(CarBuildVM)) { EvnMVVM::BindAll(CarBuildVM, this, [this]() { UpdateTitle(); }); }
	Refresh();
}

void URepairPopupUserWidget::UnbindVMs()
{
	for (UMVVMViewModelBase* VM : TArray<UMVVMViewModelBase*>{ GarageVM, ServiceVM, CarBuildVM })
	{
		if (IsValid(VM)) { EvnMVVM::UnbindAll(VM, this); }
	}
}

void URepairPopupUserWidget::NativeDestruct()
{
	UnbindVMs();
	Super::NativeDestruct();
}

void URepairPopupUserWidget::UpdateTitle()
{
	if (IsValid(TextTitle) && IsValid(CarBuildVM))
	{
		// "REPAIR <VEHICLE NAME>?"
		TextTitle->SetText(FText::Format(TitleFormat, FText::FromString(CarBuildVM->GetCarName().ToString().ToUpper())));
	}
}

void URepairPopupUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
}

void URepairPopupUserWidget::ApplyLabels()
{
	if (IsValid(CancelButtonBase)) { CancelButtonBase->SetLabel(CancelText); }
	if (IsValid(ConfirmButtonBase)) { ConfirmButtonBase->SetLabel(ConfirmText); }
}

void URepairPopupUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true; // ESC closes the popup

	if (IsValid(CancelButtonBase))  { CancelButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleCancelClicked); }
	if (IsValid(ConfirmButtonBase)) { ConfirmButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleConfirmClicked); }
}

void URepairPopupUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);

	// Every time the popup opens it starts on the details page.
	if (IsValid(WidgetSwitcherContent)) { WidgetSwitcherContent->SetActiveWidgetIndex(ContentIndexDetails); }
	Refresh();
}

void URepairPopupUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool URepairPopupUserWidget::NativeOnHandleBackAction()
{
	HandleCancelClicked();
	return true;
}

UWidget* URepairPopupUserWidget::NativeGetDesiredFocusTarget() const
{
	return ConfirmButtonBase;
}

void URepairPopupUserWidget::Refresh()
{
	UpdateTitle();
	if (!IsValid(GarageVM) || !IsValid(ServiceVM)) { return; }

	const int32 Price = ServiceVM->GetPrice();
	if (IsValid(TextCurrentHP))
	{
		TextCurrentHP->SetText(FText::Format(HPChangeFormat, FText::FromString(EvnFormat::Percent(ServiceVM->GetPercent()))));
	}
	if (IsValid(TextRepairCost)) { TextRepairCost->SetText(FText::FromString(EvnFormat::Money(Price))); }
	if (IsValid(TextMoneyAfter)) { TextMoneyAfter->SetText(FText::FromString(EvnFormat::Money(GarageVM->GetMoney() - Price))); }
	UpdateConfirmPrice();
}

void URepairPopupUserWidget::UpdateConfirmPrice()
{
	if (!IsValid(ConfirmButtonBase)) { return; }

	// Price stays visible on both pages (details and after Repair).
	if (IsValid(ServiceVM))
	{
		ConfirmButtonBase->SetPrice(ServiceVM->GetPrice());
	}
	else
	{
		ConfirmButtonBase->ClearPrice();
	}
}

void URepairPopupUserWidget::HandleConfirmClicked()
{
	const bool bOnDetails = !IsValid(WidgetSwitcherContent) || WidgetSwitcherContent->GetActiveWidgetIndex() == ContentIndexDetails;
	if (!bOnDetails)
	{
		Close(); // second press after repair closes the popup
		return;
	}

	if (!IsValid(GarageVM) || !IsValid(ServiceVM)) { return; }
	if (GarageVM->GetMoney() < ServiceVM->GetPrice() || ServiceVM->GetPercent() >= 1.f)
	{
		UIPrint(TEXT("Repair: not enough money or already at 100%"), FColor::Red);
		return;
	}

	GarageVM->SetMoney(GarageVM->GetMoney() - ServiceVM->GetPrice());
	ServiceVM->SetPercent(1.f);

	if (IsValid(WidgetSwitcherContent)) { WidgetSwitcherContent->SetActiveWidgetIndex(ContentIndexRepaired); }
	UpdateConfirmPrice();
	UIPrint(TEXT("Repair complete"), FColor::Green);
	OnRepaired.Broadcast();
}

void URepairPopupUserWidget::HandleCancelClicked()
{
	UIPrint(TEXT("Repair popup: cancel"), FColor::Orange);
	Close();
}

void URepairPopupUserWidget::Close()
{
	DeactivateWidget();
	OnClosed.Broadcast();
}

#undef LOCTEXT_NAMESPACE
