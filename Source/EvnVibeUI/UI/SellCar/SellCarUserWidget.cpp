#include "SellCarUserWidget.h"
#include "UI/SwapCar/CarInfo.h"
#include "UI/SwapCar/CarInfoUserWidget.h"
#include "UI/SwapCar/CarCardButtonBase.h"
#include "UI/SwapCar/CarCollectionUserWidget.h"
#include "UI/Widgets/GlobalHeaderUserWidget.h"
#include "UI/SellCar/SellConfirmPopupUserWidget.h"
#include "UI/Widgets/KeepLastVehiclePopupUserWidget.h"
#include "UI/VMs/GarageVM.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Common/UIDebug.h"
#include "UI/Common/EvnFormat.h"
#include "Components/TextBlock.h"
#include "Animation/WidgetAnimation.h"
#include "Blueprint/WidgetTree.h"
#include "CommonUITypes.h"
#include "Input/CommonUIInputTypes.h"

#define LOCTEXT_NAMESPACE "SellCar"

namespace
{
	const TCHAR* SellCarInputTablePath = TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions");

	bool SellCarHasRow(const FDataTableRowHandle& H)
	{
		return !H.IsNull() && H.GetRow<FCommonInputActionDataBase>(TEXT("SellCar")) != nullptr;
	}
}

void USellCarUserWidget::SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM)
{
	GarageVM   = InGarageVM;
	CarBuildVM = InCarBuildVM;
	if (IsValid(GlobalHeader)) GlobalHeader->SetVM(GarageVM);
}

void USellCarUserWidget::ResolveCollection()
{
	if ((!IsValid(CarCollection) || !IsValid(SellConfirm) || !IsValid(KeepLastVehicle)) && WidgetTree)
	{
		WidgetTree->ForEachWidget([this](UWidget* W)
		{
			if (!CarCollection) CarCollection = Cast<UCarCollectionUserWidget>(W);
			if (!SellConfirm)     SellConfirm     = Cast<USellConfirmPopupUserWidget>(W);
			if (!KeepLastVehicle) KeepLastVehicle = Cast<UKeepLastVehiclePopupUserWidget>(W);
		});
	}
	if (IsValid(KeepLastVehicle) && !KeepLastVehicle->OnClosed.IsBoundToObject(this))
	{
		KeepLastVehicle->OnClosed.AddWeakLambda(this, [this]()
		{
			if (IsValid(CarCollection)) if (UWidget* Card = CarCollection->GetSelectedCard()) Card->SetFocus();
		});
	}
	if (IsValid(SellConfirm) && !SellConfirm->OnSellConfirmed.IsBoundToObject(this))
	{
		SellConfirm->OnSellConfirmed.AddUObject(this, &ThisClass::SellSelected);
		SellConfirm->OnClosed.AddWeakLambda(this, [this]()
		{
			if (IsValid(CarCollection)) if (UWidget* Card = CarCollection->GetSelectedCard()) Card->SetFocus();
		});
	}
	if (IsValid(CarCollection) && !CarCollection->OnCarSelected.IsBoundToObject(this))
	{
		CarCollection->OnCarSelected.AddUObject(this, &ThisClass::HandleCarSelected);
		CarCollection->OnCarConfirmed.AddWeakLambda(this, [this](int32) { ReviewSale(); });
	}
}

void USellCarUserWidget::ApplyKeyTexts()
{
	if (IsValid(CarCollection))
	{
		CarCollection->SetKeyTexts(LOCTEXT("KeyReview", "Review sale"), LOCTEXT("KeyBack", "Back"), LOCTEXT("KeyBrowse", "Browse cars"));
		CarCollection->SetCardTopText(ECarCardTopText::SellPrice); // cards: "$18,000 / SELL"
	}
}

void USellCarUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	// Designer preview: show the collection's selected car in the info panel.
	ResolveCollection();
	ApplyKeyTexts();
	if (IsValid(CarCollection)) HandleCarSelected(CarCollection->GetSelectedIndex());
}

void USellCarUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true;
	ResolveCollection();

	UDataTable* Table = LoadObject<UDataTable>(nullptr, SellCarInputTablePath);
	auto Fill = [Table](FDataTableRowHandle& H, const TCHAR* Row)
	{
		if (!H.DataTable) H.DataTable = Table;
		if (H.RowName.IsNone()) H.RowName = Row;
	};
	Fill(SelectAction, TEXT("Select"));
	Fill(BackAction, TEXT("Back"));
	Fill(BrowseLeftAction, TEXT("BrowseLeft"));
	Fill(BrowseRightAction, TEXT("BrowseRight"));

	if (SellCarHasRow(SelectAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(SelectAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleSelectAction))));
	if (SellCarHasRow(BackAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BackAction, false, FSimpleDelegate::CreateWeakLambda(this, [this]() { NativeOnHandleBackAction(); }))));
	if (SellCarHasRow(BrowseLeftAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BrowseLeftAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowseLeftAction))));
	if (SellCarHasRow(BrowseRightAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BrowseRightAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowseRightAction))));

	if (IsValid(CarCollection)) CarCollection->SetKeyActions(SelectAction, BackAction);
	ApplyKeyTexts(); // after SetKeyActions, so the input row names do not override them
}

void USellCarUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	if (IsValid(SellConfirm))     SellConfirm->SetVisibility(ESlateVisibility::Collapsed);     // hidden until E
	if (IsValid(KeepLastVehicle)) KeepLastVehicle->SetVisibility(ESlateVisibility::Collapsed); // hidden until E
	if (IsValid(CarCollection)) CarCollection->SetFilter(ESwapCarFilter::All); // first card selected
}

void USellCarUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool USellCarUserWidget::NativeOnHandleBackAction()
{
	if (!IsActivated()) return false;
	// Popup open -> ESC = Keep vehicle, not back to the Garage.
	if (IsValid(SellConfirm) && SellConfirm->IsActivated())         { SellConfirm->Cancel(); return true; }
	if (IsValid(KeepLastVehicle) && KeepLastVehicle->IsActivated()) { KeepLastVehicle->Cancel(); return true; }
	UIPrint(TEXT("Sell Car: back [ESC] -> Garage"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
	return true;
}

UWidget* USellCarUserWidget::NativeGetDesiredFocusTarget() const
{
	return IsValid(CarCollection) ? CarCollection->GetSelectedCard() : nullptr;
}

void USellCarUserWidget::HandleBrowseLeftAction()
{
	if (IsPopupOpen()) return;
	if (IsValid(CarCollection)) CarCollection->Browse(-1);
}

void USellCarUserWidget::HandleBrowseRightAction()
{
	if (IsPopupOpen()) return;
	if (IsValid(CarCollection)) CarCollection->Browse(+1);
}

void USellCarUserWidget::HandleCarSelected(int32 CarIndex)
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetCarAt(CarIndex) : nullptr;
	if (Car && IsValid(CarInfo))
	{
		// "02 / SELECTED VEHICLE"
		CarInfo->SetCarWithHeader(*Car, FText::Format(LOCTEXT("Selected", "{0} / SELECTED VEHICLE"),
			FText::FromString(FString::Printf(TEXT("%02d"), CarIndex + 1))));
	}
}

bool USellCarUserWidget::IsPopupOpen() const
{
	return (IsValid(SellConfirm) && SellConfirm->IsActivated())
		|| (IsValid(KeepLastVehicle) && KeepLastVehicle->IsActivated());
}

int32 USellCarUserWidget::GetUsableVehicleCount() const
{
	int32 Count = 0;
	if (IsValid(CarCollection))
	{
		for (int32 i = 0; i < CarCollection->GetCarCount(); ++i)
		{
			if (CarCollection->GetCarAt(i)->bIsUsable) ++Count;
		}
	}
	return Count;
}

void USellCarUserWidget::HandleSelectAction()
{
	// SellConfirm open -> E = Sell; KeepLastVehicle open -> nothing ("Cannot sell"); otherwise E = Review sale.
	if (IsValid(SellConfirm) && SellConfirm->IsActivated()) SellConfirm->Confirm();
	else if (!IsPopupOpen()) ReviewSale();
}

void USellCarUserWidget::ReviewSale()
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetSelectedCar() : nullptr;
	if (!Car || IsPopupOpen()) return;

	// Selling the only usable vehicle is not allowed -> "KEEP YOUR LAST VEHICLE".
	const int32 Usable = GetUsableVehicleCount();
	if (Car->bIsUsable && Usable <= 1)
	{
		if (IsValid(KeepLastVehicle))
		{
			KeepLastVehicle->SetUsableVehicleCount(Usable);
			KeepLastVehicle->ActivateWidget();
		}
		UIPrint(TEXT("Sell Car: blocked, last usable vehicle"), FColor::Orange);
		return;
	}
	if (!IsValid(SellConfirm)) return;

	const FText ActiveCar = IsValid(CarBuildVM) ? CarBuildVM->GetCarName() : FText::GetEmpty();
	SellConfirm->Setup(*Car, IsValid(GarageVM) ? GarageVM->GetMoney() : 0, ActiveCar);
	SellConfirm->ActivateWidget();
	UIPrint(FString::Printf(TEXT("Sell Car: review sale %s"), *Car->CarName.ToString()), FColor::Green);
}

void USellCarUserWidget::SellSelected()
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetSelectedCar() : nullptr;
	if (!Car) return;

	const FCarInfo Sold = *Car; // copy: the collection removes it below
	if (IsValid(GarageVM)) GarageVM->SetMoney(GarageVM->GetMoney() + Sold.SellPrice);
	CarCollection->RemoveCar(CarCollection->GetSelectedIndex());
	UIPrint(FString::Printf(TEXT("Sell Car: sold %s for %d"), *Sold.CarName.ToString(), Sold.SellPrice), FColor::Green);
	OnCarSold.Broadcast(Sold);

	// "VEHICLE SOLD" toast.
	if (IsValid(TextInfo))
	{
		TextInfo->SetText(FText::Format(LOCTEXT("SoldInfo", "{0} removed. +{1} received. Autosaved."),
			Sold.CarName, FText::FromString(EvnFormat::Money(Sold.SellPrice))));
	}
	if (PlayVehicleSoldAnim)
	{
		StopAnimation(PlayVehicleSoldAnim);
		PlayAnimation(PlayVehicleSoldAnim, 0.f); // always from the start
	}
}

#undef LOCTEXT_NAMESPACE
