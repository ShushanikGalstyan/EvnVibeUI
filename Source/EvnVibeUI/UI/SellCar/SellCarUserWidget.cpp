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
#include "CommonUITypes.h"
#include "Input/CommonUIInputTypes.h"

#define LOCTEXT_NAMESPACE "SellCar"

namespace
{
	bool SellCarHasRow(const FDataTableRowHandle& H)
	{
		return !H.IsNull() && H.GetRow<FCommonInputActionDataBase>(TEXT("SellCar")) != nullptr;
	}
}

void USellCarUserWidget::SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM)
{
	GarageVM   = InGarageVM;
	CarBuildVM = InCarBuildVM;
	if (IsValid(GlobalHeader)) { GlobalHeader->SetVM(GarageVM); }
}

void USellCarUserWidget::ResolveCollection()
{
	if (IsValid(KeepLastVehicle) && !KeepLastVehicle->OnClosed.IsBoundToObject(this))
	{
		KeepLastVehicle->OnClosed.AddUObject(this, &ThisClass::FocusSelectedCard);
	}
	if (IsValid(SellConfirm) && !SellConfirm->OnSellConfirmed.IsBoundToObject(this))
	{
		SellConfirm->OnSellConfirmed.AddUObject(this, &ThisClass::SellSelected);
		SellConfirm->OnClosed.AddUObject(this, &ThisClass::FocusSelectedCard);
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
		CarCollection->SetKeyTexts(SelectHintText, BackHintText, BrowseHintText);
		CarCollection->SetCardTopText(ECarCardTopText::SellPrice); // cards: "$18,000 / SELL"
	}
}

void USellCarUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
	// Designer preview: show the collection's selected car in the info panel.
	ResolveCollection();
	ApplyKeyTexts();
	if (IsValid(CarCollection)) { HandleCarSelected(CarCollection->GetSelectedIndex()); }
}

void USellCarUserWidget::ApplyLabels()
{
	if (IsValid(GlobalHeader)) { GlobalHeader->SetTitle(TitleText); }
}

void USellCarUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true;
	ResolveCollection();

	auto Bind = [this](const FDataTableRowHandle& Action, const FSimpleDelegate& Delegate)
	{
		if (SellCarHasRow(Action)) { ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(Action, false, Delegate))); }
	};
	Bind(SelectAction,      FSimpleDelegate::CreateUObject(this, &ThisClass::HandleSelectAction));
	// ESC: explicit binding (bIsBackHandler alone needs CommonUI's default back action in project settings).
	Bind(BackAction,        FSimpleDelegate::CreateWeakLambda(this, [this]() { NativeOnHandleBackAction(); }));
	Bind(BrowseLeftAction,  FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowse, -1));
	Bind(BrowseRightAction, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowse, +1));

	if (IsValid(CarCollection)) { CarCollection->SetKeyActions(SelectAction, BackAction); }
	ApplyKeyTexts(); // after SetKeyActions, so the input row names do not override them
}

void USellCarUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	if (IsValid(SellConfirm))     { SellConfirm->SetVisibility(ESlateVisibility::Collapsed); }     // hidden until E
	if (IsValid(KeepLastVehicle)) { KeepLastVehicle->SetVisibility(ESlateVisibility::Collapsed); } // hidden until E
	if (IsValid(CarCollection)) { CarCollection->SetFilter(ESwapCarFilter::All); } // first card selected
}

void USellCarUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool USellCarUserWidget::NativeOnHandleBackAction()
{
	if (!IsActivated()) { return false; }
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

void USellCarUserWidget::HandleBrowse(int32 Dir)
{
	if (!IsPopupOpen() && IsValid(CarCollection)) { CarCollection->Browse(Dir); }
}

void USellCarUserWidget::HandleCarSelected(int32 CarIndex)
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetCarAt(CarIndex) : nullptr;
	if (Car && IsValid(CarInfo))
	{
		// "02 / SELECTED VEHICLE"
		CarInfo->SetCarWithHeader(*Car, FText::Format(SelectedHeaderFormat,
			FText::FromString(FString::Printf(TEXT("%02d"), CarIndex + 1))));
	}
}

void USellCarUserWidget::FocusSelectedCard()
{
	if (UWidget* Card = NativeGetDesiredFocusTarget()) { Card->SetFocus(); }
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
			if (CarCollection->GetCarAt(i)->bIsUsable) { ++Count; }
		}
	}
	return Count;
}

void USellCarUserWidget::HandleSelectAction()
{
	// SellConfirm open -> E = Sell; KeepLastVehicle open -> nothing ("Cannot sell"); otherwise E = Review sale.
	if (IsValid(SellConfirm) && SellConfirm->IsActivated()) { SellConfirm->Confirm(); }
	else if (!IsPopupOpen()) { ReviewSale(); }
}

void USellCarUserWidget::ReviewSale()
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetSelectedCar() : nullptr;
	if (!Car || IsPopupOpen()) { return; }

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
	if (!IsValid(SellConfirm)) { return; }

	const FText ActiveCar = IsValid(CarBuildVM) ? CarBuildVM->GetCarName() : FText::GetEmpty();
	SellConfirm->Setup(*Car, IsValid(GarageVM) ? GarageVM->GetMoney() : 0, ActiveCar);
	SellConfirm->ActivateWidget();
	UIPrint(FString::Printf(TEXT("Sell Car: review sale %s"), *Car->CarName.ToString()), FColor::Green);
}

void USellCarUserWidget::SellSelected()
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetSelectedCar() : nullptr;
	if (!Car) { return; }

	const FCarInfo Sold = *Car; // copy: the collection removes it below
	if (IsValid(GarageVM)) { GarageVM->SetMoney(GarageVM->GetMoney() + Sold.SellPrice); }
	CarCollection->RemoveCar(CarCollection->GetSelectedIndex());
	UIPrint(FString::Printf(TEXT("Sell Car: sold %s for %d"), *Sold.CarName.ToString(), Sold.SellPrice), FColor::Green);
	OnCarSold.Broadcast(Sold);

	// "VEHICLE SOLD" toast.
	if (IsValid(TextInfo))
	{
		TextInfo->SetText(FText::Format(SoldInfoFormat,
			Sold.CarName, FText::FromString(EvnFormat::Money(Sold.SellPrice))));
	}
	if (IsValid(PlayVehicleSoldAnim))
	{
		StopAnimation(PlayVehicleSoldAnim);
		PlayAnimation(PlayVehicleSoldAnim, 0.f); // always from the start
	}
}

#undef LOCTEXT_NAMESPACE
