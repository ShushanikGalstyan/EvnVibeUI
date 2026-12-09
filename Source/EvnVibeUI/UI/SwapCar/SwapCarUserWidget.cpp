#include "SwapCarUserWidget.h"
#include "UI/Widgets/CarDamagedUserWidget.h"
#include "CarInfo.h"
#include "CarInfoUserWidget.h"
#include "CarCardButtonBase.h"
#include "CarCollectionUserWidget.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Widgets/GlobalHeaderUserWidget.h"
#include "UI/Common/UIDebug.h"
#include "Blueprint/WidgetTree.h"
#include "CommonUITypes.h"
#include "Input/CommonUIInputTypes.h"

#define LOCTEXT_NAMESPACE "SwapCar"

namespace
{
	const TCHAR* SwapCarInputTablePath = TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions");

	bool SwapCarHasRow(const FDataTableRowHandle& H)
	{
		return !H.IsNull() && H.GetRow<FCommonInputActionDataBase>(TEXT("SwapCar")) != nullptr;
	}
}

void USwapCarUserWidget::SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM)
{
	GarageVM   = InGarageVM;
	CarBuildVM = InCarBuildVM;
	if (IsValid(GlobalHeader)) GlobalHeader->SetVM(GarageVM);
}

const FCarInfo* USwapCarUserWidget::GetEquippedCar() const
{
	return IsValid(CarCollection) ? CarCollection->GetCarAt(EquippedIndex) : nullptr;
}

void USwapCarUserWidget::ResolveCollection()
{
	if ((!IsValid(CarCollection) || !IsValid(CarDamage)) && WidgetTree)
	{
		WidgetTree->ForEachWidget([this](UWidget* W)
		{
			if (!CarCollection) CarCollection = Cast<UCarCollectionUserWidget>(W);
			if (!CarDamage)     CarDamage     = Cast<UCarDamagedUserWidget>(W);
		});
	}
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
		CarCollection->SetKeyTexts(LOCTEXT("KeyEquip", "Equip selected car"), LOCTEXT("KeyBack", "Back"), LOCTEXT("KeyBrowse", "Browse cars"));
		CarCollection->SetCardTopText(ECarCardTopText::Rating); // cards: "D 100"
	}
}

void USwapCarUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	// Designer preview: the collection already selected its first car -> show it in the info panel.
	ResolveCollection();
	ApplyKeyTexts();
	if (IsValid(CarCollection)) HandleCarSelected(CarCollection->GetSelectedIndex());
}

void USwapCarUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true; // ESC -> back
	ResolveCollection();

	// Default input rows (DT_CommonInputActions). BrowseLeft / BrowseRight are used only if those rows exist.
	UDataTable* Table = LoadObject<UDataTable>(nullptr, SwapCarInputTablePath);
	auto Fill = [Table](FDataTableRowHandle& H, const TCHAR* Row)
	{
		if (!H.DataTable) H.DataTable = Table;
		if (H.RowName.IsNone()) H.RowName = Row;
	};
	Fill(SelectAction, TEXT("Select"));
	Fill(BackAction, TEXT("Back"));
	Fill(BrowseLeftAction, TEXT("BrowseLeft"));
	Fill(BrowseRightAction, TEXT("BrowseRight"));

	if (SwapCarHasRow(SelectAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(SelectAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleSelectAction))));
	// ESC: explicit binding (bIsBackHandler alone needs CommonUI's default back action in project settings).
	if (SwapCarHasRow(BackAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BackAction, false, FSimpleDelegate::CreateWeakLambda(this, [this]() { NativeOnHandleBackAction(); }))));
	if (SwapCarHasRow(BrowseLeftAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BrowseLeftAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowseLeftAction))));
	if (SwapCarHasRow(BrowseRightAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BrowseRightAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowseRightAction))));

	if (IsValid(CarCollection)) CarCollection->SetKeyActions(SelectAction, BackAction);
	ApplyKeyTexts();
}

void USwapCarUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);

	// Opens on ALL with the first card selected.
	if (IsValid(CarCollection)) CarCollection->SetFilter(ESwapCarFilter::All);
}

void USwapCarUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool USwapCarUserWidget::NativeOnHandleBackAction()
{
	if (!IsActivated()) return false;
	UIPrint(TEXT("Swap Car: back [ESC] -> Garage"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
	return true;
}

UWidget* USwapCarUserWidget::NativeGetDesiredFocusTarget() const
{
	return IsValid(CarCollection) ? CarCollection->GetSelectedCard() : nullptr;
}

void USwapCarUserWidget::HandleBrowseLeftAction()
{
	if (IsValid(CarCollection)) CarCollection->Browse(-1);
}

void USwapCarUserWidget::HandleBrowseRightAction()
{
	if (IsValid(CarCollection)) CarCollection->Browse(+1);
}

void USwapCarUserWidget::HandleCarSelected(int32 CarIndex)
{
	const FCarInfo* Car = IsValid(CarCollection) ? CarCollection->GetCarAt(CarIndex) : nullptr;
	if (Car && IsValid(CarInfo)) CarInfo->SetCar(*Car, CarIndex == EquippedIndex, CarIndex);
}

void USwapCarUserWidget::EquipSelected()
{
	if (!IsValid(CarCollection) || !CarCollection->GetSelectedCar()) return;

	EquippedIndex = CarCollection->GetSelectedIndex();
	WriteEquippedToVM();
	HandleCarSelected(EquippedIndex); // header -> "01 / EQUIPPED VEHICLE"
	UIPrint(FString::Printf(TEXT("Swap Car: equipped %s"), *GetEquippedCar()->CarName.ToString()), FColor::Green);
	OnCarEquipped.Broadcast(EquippedIndex);
}

void USwapCarUserWidget::WriteEquippedToVM()
{
	const FCarInfo* Car = GetEquippedCar();
	if (!IsValid(CarBuildVM) || !Car) return;

	CarBuildVM->SetBuildIndex(FText::Format(LOCTEXT("BuildIdx", "{0} / YOUR CURRENT BUILD"), FText::FromString(FString::Printf(TEXT("%02d"), EquippedIndex + 1))));
	CarBuildVM->SetCarName(FText::FromString(Car->CarName.ToString().ToUpper()));
	CarBuildVM->SetCarClass(Car->GetClassText());
	CarBuildVM->SetCountry(Car->Country);
	CarBuildVM->SetRating(Car->GetRatingText());
}

#undef LOCTEXT_NAMESPACE
