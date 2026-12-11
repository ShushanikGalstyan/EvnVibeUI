#include "CarCollectionUserWidget.h"
#include "CarDataAsset.h"
#include "CarCardButtonBase.h"
#include "UI/Widgets/KeyHintUserWidget.h"
#include "UI/Common/UIDebug.h"
#include "Components/TextBlock.h"
#include "Components/PanelWidget.h"
#include "Components/ScrollBox.h"
#include "Framework/Application/SlateApplication.h"

#define LOCTEXT_NAMESPACE "CarCollection"

void UCarCollectionUserWidget::FillOwnedCars()
{
	if (bOwnedCarsFilled) { return; }
	OwnedCars.Reset();
	if (IsValid(CarsData))
	{
		for (const FCarInfo& Car : CarsData->Cars)
		{
			if (Car.bIsOwned) { OwnedCars.Add(Car); }
		}
	}
	// In the Designer keep re-reading the asset so edits to DA_Cars show up; at runtime copy once.
	bOwnedCarsFilled = !IsDesignTime();
}

const FCarInfo* UCarCollectionUserWidget::GetCarAt(int32 CarIndex) const
{
	return OwnedCars.IsValidIndex(CarIndex) ? &OwnedCars[CarIndex] : nullptr;
}

int32 UCarCollectionUserWidget::GetCarCount() const
{
	return OwnedCars.Num();
}

void UCarCollectionUserWidget::RemoveCar(int32 CarIndex)
{
	if (!OwnedCars.IsValidIndex(CarIndex)) { return; }
	OwnedCars.RemoveAt(CarIndex);
	RebuildCards(); // first card selected again
}

UCarCardButtonBase* UCarCollectionUserWidget::GetSelectedCard() const
{
	const int32 CardIdx = VisibleIndices.Find(SelectedIndex);
	return Cards.IsValidIndex(CardIdx) ? Cards[CardIdx].Get() : nullptr;
}

void UCarCollectionUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
	// Show DA_Cars right away (also in the Designer).
	SetFilter(Filter);
}

void UCarCollectionUserWidget::ApplyLabels()
{
	if (IsValid(AllTabButtonBase)) { AllTabButtonBase->SetLabel(AllTabText); }
	if (IsValid(ClassicTabButtonBase)) { ClassicTabButtonBase->SetLabel(ClassicTabText); }
}

void UCarCollectionUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (IsValid(AllTabButtonBase))     { AllTabButtonBase->OnClicked().AddWeakLambda(this, [this]() { SetFilter(ESwapCarFilter::All); }); }
	if (IsValid(ClassicTabButtonBase)) { ClassicTabButtonBase->OnClicked().AddWeakLambda(this, [this]() { SetFilter(ESwapCarFilter::Classic); }); }
}

void UCarCollectionUserWidget::SetKeyActions(const FDataTableRowHandle& InSelectAction, const FDataTableRowHandle& InBackAction)
{
	if (IsValid(EquipKey) && !InSelectAction.IsNull()) { EquipKey->SetInputAction(InSelectAction); }
	if (IsValid(BackKey) && !InBackAction.IsNull())    { BackKey->SetInputAction(InBackAction); }
}

void UCarCollectionUserWidget::SetKeyTexts(const FText& InSelectText, const FText& InBackText, const FText& InBrowseText)
{
	if (IsValid(EquipKey))  { EquipKey->SetActionText(InSelectText); }
	if (IsValid(BackKey))   { BackKey->SetActionText(InBackText); }
	if (IsValid(BrowseKey)) { BrowseKey->SetActionText(InBrowseText); }
}

void UCarCollectionUserWidget::UpdateCountText()
{
	if (IsValid(TextCollectionCount))
	{
		TextCollectionCount->SetText(FText::Format(CountFormat, FText::AsNumber(VisibleIndices.Num())));
	}
}

void UCarCollectionUserWidget::SetCardTopText(ECarCardTopText InTopText)
{
	if (CardTopText == InTopText) { return; }
	CardTopText = InTopText;
	RebuildCards();
}

void UCarCollectionUserWidget::SetFilter(ESwapCarFilter InFilter)
{
	Filter = InFilter;
	if (IsValid(AllTabButtonBase))     { AllTabButtonBase->SetTabActive(Filter == ESwapCarFilter::All); }
	if (IsValid(ClassicTabButtonBase)) { ClassicTabButtonBase->SetTabActive(Filter == ESwapCarFilter::Classic); }
	RebuildCards();
}

void UCarCollectionUserWidget::RebuildCards()
{
	FillOwnedCars();
	UpdateVisibleIndices();
	UpdateCountText(); // "N CARS" = cars of the current tab

	Cards.Reset();
	if (IsValid(PanelCards))
	{
		PanelCards->ClearChildren();
		if (IsValid(CardClass.Get()))
		{
			for (const int32 CarIndex : VisibleIndices) { AddCard(CarIndex); }
		}
		else if (!IsDesignTime())
		{
			UIPrint(TEXT("Car collection: CardClass is not set"), FColor::Red);
		}
	}

	// The first card is always selected after the list is (re)built.
	SelectedIndex = INDEX_NONE;
	SelectCar(VisibleIndices.Num() > 0 ? VisibleIndices[0] : INDEX_NONE);
}

void UCarCollectionUserWidget::UpdateVisibleIndices()
{
	VisibleIndices.Reset();
	for (int32 i = 0; i < GetCarCount(); ++i)
	{
		if (Filter == ESwapCarFilter::All || GetCarAt(i)->bIsClassic) { VisibleIndices.Add(i); }
	}
}

void UCarCollectionUserWidget::AddCard(int32 CarIndex)
{
	const FCarInfo* Car = GetCarAt(CarIndex);
	UCarCardButtonBase* Card = Car ? CreateWidget<UCarCardButtonBase>(this, CardClass) : nullptr;
	if (!IsValid(Card)) { return; }

	Card->SetCar(*Car, CardTopText);
	Card->OnClicked().AddWeakLambda(this, [this, CarIndex]()
	{
		// First click selects, clicking the selected card confirms it.
		if (SelectedIndex == CarIndex) { OnCarConfirmed.Broadcast(CarIndex); }
		else { SelectCar(CarIndex); }
	});
	Card->OnFocusReceived().AddWeakLambda(this, [this, CarIndex]()
	{
		// Keyboard / gamepad navigation selects the focused card.
		// A mouse press also focuses the card: skip it, otherwise the click that follows
		// would see the card as already selected and equip it on the first click.
		if (FSlateApplication::IsInitialized() && FSlateApplication::Get().GetPressedMouseButtons().Num() > 0) { return; }
		if (SelectedIndex != CarIndex) { SelectCar(CarIndex); }
	});
	PanelCards->AddChild(Card);
	Cards.Add(Card);
}

void UCarCollectionUserWidget::SelectCar(int32 CarIndex)
{
	SelectedIndex = CarIndex;

	// Only one card is selected: the card deselects the others itself.
	if (UCarCardButtonBase* Card = GetSelectedCard())
	{
		Card->SelectExclusive();
		// Keep the selected card on screen (A / D / arrows past the visible cards).
		if (IsValid(ScrollBoxCards)) { ScrollBoxCards->ScrollWidgetIntoView(Card, true, EDescendantScrollDestination::IntoView); }
	}

	if (GetCarAt(SelectedIndex)) { OnCarSelected.Broadcast(SelectedIndex); }
}

void UCarCollectionUserWidget::Browse(int32 Direction)
{
	if (VisibleIndices.Num() == 0) { return; }
	const int32 Cur  = FMath::Max(VisibleIndices.Find(SelectedIndex), 0);
	const int32 Next = (Cur + Direction + VisibleIndices.Num()) % VisibleIndices.Num();
	SelectCar(VisibleIndices[Next]);
	if (UCarCardButtonBase* Card = GetSelectedCard()) { Card->SetFocus(); }
}

#undef LOCTEXT_NAMESPACE
