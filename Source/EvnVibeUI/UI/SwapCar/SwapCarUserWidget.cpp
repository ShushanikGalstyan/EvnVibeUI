#include "SwapCarUserWidget.h"
#include "UI/Widgets/CarDamagedUserWidget.h"
#include "CarInfo.h"
#include "CarInfoUserWidget.h"
#include "CarCardButtonBase.h"
#include "CarCollectionUserWidget.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Widgets/GlobalHeaderUserWidget.h"
#include "UI/Common/UIDebug.h"
#include "CommonUITypes.h"
#include "Input/CommonUIInputTypes.h"

#define LOCTEXT_NAMESPACE "SwapCar"

namespace
{
	bool SwapCarHasRow(const FDataTableRowHandle& H)
	{
		return !H.IsNull() && H.GetRow<FCommonInputActionDataBase>(TEXT("SwapCar")) != nullptr;
	}
}

void USwapCarUserWidget::SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM)
{
	GarageVM   = InGarageVM;
	CarBuildVM = InCarBuildVM;
	if (IsValid(GlobalHeader)) { GlobalHeader->SetVM(GarageVM); }
}

const FCarInfo* USwapCarUserWidget::GetEquippedCar() const
{
	return IsValid(CarCollection) ? CarCollection->GetCarAt(EquippedIndex) : nullptr;
}

void USwapCarUserWidget::ResolveCollection()
{
	if (IsValid(CarCollection) && !CarCollection->OnCarSelected.IsBoundToObject(this))
	{
		CarCollection->OnCarSelected.AddUObject(this, &ThisClass::HandleCarSelected);
		CarCollection->OnCarConfirmed.AddWeakLambda(this, [this](int32) { EquipSelected(); });
	}
}

void USwapCarUserWidget::ApplyKeyTexts()
{
	if (IsValid(CarCollection))
	{
		CarCollection->SetKeyTexts(SelectHintText, BackHintText, BrowseHintText);
		CarCollection->SetCardTopText(ECarCardTopText::Rating); // cards: "D 100"
	}
}

void USwapCarUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
	// Designer preview: the collection already selected its first car -> show it in the info panel.
	ResolveCollection();
	ApplyKeyTexts();
	if (IsValid(CarCollection)) { HandleCarSelected(CarCollection->GetSelectedIndex()); }
}

void USwapCarUserWidget::ApplyLabels()
{
	if (IsValid(GlobalHeader)) { GlobalHeader->SetTitle(TitleText); }
}

void USwapCarUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true; // ESC -> back
	ResolveCollection();

	auto Bind = [this](const FDataTableRowHandle& Action, const FSimpleDelegate& Delegate)
	{
		if (SwapCarHasRow(Action)) { ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(Action, false, Delegate))); }
	};
	Bind(SelectAction,      FSimpleDelegate::CreateUObject(this, &ThisClass::HandleSelectAction));
	// ESC: explicit binding (bIsBackHandler alone needs CommonUI's default back action in project settings).
	Bind(BackAction,        FSimpleDelegate::CreateWeakLambda(this, [this]() { NativeOnHandleBackAction(); }));
	Bind(BrowseLeftAction,  FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowse, -1));
	Bind(BrowseRightAction, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowse, +1));

	if (IsValid(CarCollection)) { CarCollection->SetKeyActions(SelectAction, BackAction); }
	ApplyKeyTexts();
}

void USwapCarUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);

	// Opens on ALL with the first card selected.
	if (IsValid(CarCollection)) { CarCollection->SetFilter(ESwapCarFilter::All); }
}

void USwapCarUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool USwapCarUserWidget::NativeOnHandleBackAction()
{
	if (!IsActivated()) { return false; }
	UIPrint(TEXT("Swap Car: back [ESC] -> Garage"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
	return true;
}

UWidget* USwapCarUserWidget::NativeGetDesiredFocusTarget() const
{
	return IsValid(CarCollection) ? CarCollection->GetSelectedCard() : nullptr;
}

void USwapCarUserWidget::HandleBrowse(int32 Dir)
{
	if (IsValid(CarCollection)) { CarCollection->Browse(Dir); }
}

void USwapCarUserWidget::HandleCarSelected(int32 CarIndex)
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetCarAt(CarIndex) : nullptr;
	if (Car && IsValid(CarInfo)) { CarInfo->SetCar(*Car, CarIndex == EquippedIndex, CarIndex); }
}

void USwapCarUserWidget::EquipSelected()
{
	if (!IsValid(CarCollection) || !CarCollection->GetSelectedCar()) { return; }

	EquippedIndex = CarCollection->GetSelectedIndex();
	WriteEquippedToVM();
	HandleCarSelected(EquippedIndex); // header -> "01 / EQUIPPED VEHICLE"
	if (const FCarInfo* Car = GetEquippedCar()) { UIPrint(FString::Printf(TEXT("Swap Car: equipped %s"), *Car->CarName.ToString()), FColor::Green); }
	OnCarEquipped.Broadcast(EquippedIndex);
}

void USwapCarUserWidget::WriteEquippedToVM()
{
	const FCarInfo* Car = GetEquippedCar();
	if (!IsValid(CarBuildVM) || !Car) { return; }

	CarBuildVM->SetBuildIndex(FText::Format(BuildIndexFormat, FText::FromString(FString::Printf(TEXT("%02d"), EquippedIndex + 1))));
	CarBuildVM->SetCarName(FText::FromString(Car->CarName.ToString().ToUpper()));
	CarBuildVM->SetCarClass(Car->GetClassText());
	CarBuildVM->SetCountry(Car->Country);
	CarBuildVM->SetRating(Car->GetRatingText());
}

#undef LOCTEXT_NAMESPACE
