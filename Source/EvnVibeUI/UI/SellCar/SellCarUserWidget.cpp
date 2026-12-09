#include "SellCarUserWidget.h"
#include "UI/SwapCar/CarInfo.h"
#include "UI/SwapCar/CarInfoUserWidget.h"
#include "UI/SwapCar/CarCardButtonBase.h"
#include "UI/SwapCar/CarCollectionUserWidget.h"
#include "UI/Widgets/GlobalHeaderUserWidget.h"
#include "UI/Common/UIDebug.h"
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

void USellCarUserWidget::SetVM(UGarageVM* InGarageVM)
{
	GarageVM = InGarageVM;
	if (IsValid(GlobalHeader)) GlobalHeader->SetVM(GarageVM);
}

void USellCarUserWidget::ResolveCollection()
{
	if (!IsValid(CarCollection) && WidgetTree)
	{
		WidgetTree->ForEachWidget([this](UWidget* W)
		{
			if (!CarCollection) CarCollection = Cast<UCarCollectionUserWidget>(W);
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
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(SelectAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::ReviewSale))));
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
	if (IsValid(CarCollection)) CarCollection->Browse(-1);
}

void USellCarUserWidget::HandleBrowseRightAction()
{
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

void USellCarUserWidget::ReviewSale()
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetSelectedCar() : nullptr;
	if (!Car) return;
	UIPrint(FString::Printf(TEXT("Sell Car: review sale %s for %d"), *Car->CarName.ToString(), Car->SellPrice), FColor::Green);
	OnReviewSale.Broadcast(CarCollection->GetSelectedIndex());
}

#undef LOCTEXT_NAMESPACE
