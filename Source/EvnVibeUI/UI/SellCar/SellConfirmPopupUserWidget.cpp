#include "SellConfirmPopupUserWidget.h"
#include "UI/SwapCar/CarInfo.h"
#include "UI/Widgets/CancelButtonBase.h"
#include "UI/Widgets/ConfirmButtonBase.h"
#include "UI/Common/EvnFormat.h"
#include "UI/Common/UIDebug.h"
#include "Components/TextBlock.h"
#include "Engine/DataTable.h"

#define LOCTEXT_NAMESPACE "SellConfirm"

void USellConfirmPopupUserWidget::Setup(const FCarInfo& InCar, int64 InCurrentMoney, const FText& InActiveCarName)
{
	if (IsValid(TextTitle))
	{
		TextTitle->SetText(FText::Format(LOCTEXT("Title", "SELL {0}?"), FText::FromString(InCar.CarName.ToString().ToUpper())));
	}
	if (IsValid(TextDescription))
	{
		TextDescription->SetText(FText::Format(
			LOCTEXT("Desc", "The {0} and its saved customization will leave your collection. Your active {1} remains available."),
			InCar.CarName, InActiveCarName));
	}
	if (IsValid(TextSalePrice))  TextSalePrice->SetText(FText::FromString(EvnFormat::Money(InCar.SellPrice)));
	if (IsValid(TextMoneyAfter)) TextMoneyAfter->SetText(FText::FromString(EvnFormat::Money(InCurrentMoney + InCar.SellPrice)));
	if (IsValid(ConfirmButtonBase)) ConfirmButtonBase->SetPrice(InCar.SellPrice);
}

void USellConfirmPopupUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true; // ESC = Keep vehicle

	UDataTable* Table = LoadObject<UDataTable>(nullptr, TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions"));
	auto MakeRow = [Table](const TCHAR* Row)
	{
		FDataTableRowHandle H;
		H.DataTable = Table;
		H.RowName = Row;
		return H;
	};
	if (IsValid(CancelButtonBase))
	{
		CancelButtonBase->SetInputAction(MakeRow(TEXT("Back")));
		CancelButtonBase->OnClicked().AddUObject(this, &ThisClass::Cancel);
	}
	if (IsValid(ConfirmButtonBase))
	{
		ConfirmButtonBase->SetInputAction(MakeRow(TEXT("Select")));
		ConfirmButtonBase->OnClicked().AddUObject(this, &ThisClass::Confirm);
	}
}

void USellConfirmPopupUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void USellConfirmPopupUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool USellConfirmPopupUserWidget::NativeOnHandleBackAction()
{
	Cancel();
	return true;
}

UWidget* USellConfirmPopupUserWidget::NativeGetDesiredFocusTarget() const
{
	return ConfirmButtonBase;
}

void USellConfirmPopupUserWidget::Confirm()
{
	if (!IsActivated()) return;
	UIPrint(TEXT("Sell popup: sell"), FColor::Green);
	DeactivateWidget();
	OnSellConfirmed.Broadcast();
	OnClosed.Broadcast();
}

void USellConfirmPopupUserWidget::Cancel()
{
	if (!IsActivated()) return;
	UIPrint(TEXT("Sell popup: keep vehicle"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
}

#undef LOCTEXT_NAMESPACE
