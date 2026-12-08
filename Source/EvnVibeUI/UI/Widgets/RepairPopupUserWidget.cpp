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

namespace
{
	const TCHAR* InputTablePath = TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions");
	constexpr int32 ContentIndexDetails  = 0;
	constexpr int32 ContentIndexRepaired = 1;
}

void URepairPopupUserWidget::SetVMs(UGarageVM* InGarageVM, UServiceVM* InServiceVM, UCarBuildVM* InCarBuildVM)
{
	UnbindVMs();
	GarageVM   = InGarageVM;
	ServiceVM  = InServiceVM;
	CarBuildVM = InCarBuildVM;

	// Any VM change (car name, money, price, percent) refreshes the popup.
	if (IsValid(GarageVM))   EvnMVVM::BindAll(GarageVM, this, [this]() { Refresh(); });
	if (IsValid(ServiceVM))  EvnMVVM::BindAll(ServiceVM, this, [this]() { Refresh(); });
	if (IsValid(CarBuildVM)) EvnMVVM::BindAll(CarBuildVM, this, [this]() { UpdateTitle(); });
	Refresh();
}

void URepairPopupUserWidget::UnbindVMs()
{
	if (IsValid(GarageVM))   EvnMVVM::UnbindAll(GarageVM, this);
	if (IsValid(ServiceVM))  EvnMVVM::UnbindAll(ServiceVM, this);
	if (IsValid(CarBuildVM)) EvnMVVM::UnbindAll(CarBuildVM, this);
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
		TextTitle->SetText(FText::Format(LOCTEXT("Title", "REPAIR {0}?"), FText::FromString(CarBuildVM->GetCarName().ToString().ToUpper())));
	}
}

void URepairPopupUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true; // ESC closes the popup

	UDataTable* Table = LoadObject<UDataTable>(nullptr, InputTablePath);
	auto MakeRow = [Table](const TCHAR* Row)
	{
		FDataTableRowHandle Handle;
		Handle.DataTable = Table;
		Handle.RowName = Row;
		return Handle;
	};
	if (IsValid(CancelButtonBase))
	{
		CancelButtonBase->SetInputAction(MakeRow(TEXT("Back")));
		CancelButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleCancelClicked);
	}
	if (IsValid(ConfirmButtonBase))
	{
		ConfirmButtonBase->SetInputAction(MakeRow(TEXT("Select")));
		ConfirmButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleConfirmClicked);
	}
}

void URepairPopupUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);

	// Every time the popup opens it starts on the details page.
	if (IsValid(WidgetSwitcherContent)) WidgetSwitcherContent->SetActiveWidgetIndex(ContentIndexDetails);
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
	if (!IsValid(GarageVM) || !IsValid(ServiceVM)) return;

	const int32 Price = ServiceVM->GetPrice();
	if (IsValid(TextCurrentHP))
	{
		TextCurrentHP->SetText(FText::FromString(FString::Printf(TEXT("%s → 100%%"), *EvnFormat::Percent(ServiceVM->GetPercent()))));
	}
	if (IsValid(TextRepairCost)) TextRepairCost->SetText(FText::FromString(EvnFormat::Money(Price)));
	if (IsValid(TextMoneyAfter)) TextMoneyAfter->SetText(FText::FromString(EvnFormat::Money(GarageVM->GetMoney() - Price)));
	UpdateConfirmPrice();
}

void URepairPopupUserWidget::UpdateConfirmPrice()
{
	if (!IsValid(ConfirmButtonBase)) return;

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
		DeactivateWidget(); // second press after repair closes the popup
		OnClosed.Broadcast();
		return;
	}

	if (!IsValid(GarageVM) || !IsValid(ServiceVM)) return;
	if (GarageVM->GetMoney() < ServiceVM->GetPrice() || ServiceVM->GetPercent() >= 1.f)
	{
		UIPrint(TEXT("Repair: not enough money or already at 100%"), FColor::Red);
		return;
	}

	GarageVM->SetMoney(GarageVM->GetMoney() - ServiceVM->GetPrice());
	ServiceVM->SetPercent(1.f);

	if (IsValid(WidgetSwitcherContent)) WidgetSwitcherContent->SetActiveWidgetIndex(ContentIndexRepaired);
	UpdateConfirmPrice();
	UIPrint(TEXT("Repair complete"), FColor::Green);
	OnRepaired.Broadcast();
}

void URepairPopupUserWidget::HandleCancelClicked()
{
	UIPrint(TEXT("Repair popup: cancel"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
}

#undef LOCTEXT_NAMESPACE
