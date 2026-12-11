#include "CarCardButtonBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

TArray<TWeakObjectPtr<UCarCardButtonBase>> UCarCardButtonBase::Cards;

UCarCardButtonBase::UCarCardButtonBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsSelectable(true);              // stays selected after click
	SetIsToggleable(false);             // clicking the selected card does not deselect it
	SetIsInteractableWhenSelected(true); // second click on the selected card = equip
}

void UCarCardButtonBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	Cards.RemoveAll([](const TWeakObjectPtr<UCarCardButtonBase>& C) { return !C.IsValid(); });
	Cards.AddUnique(this);
}

void UCarCardButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	UpdateSelectionVisuals();
}

void UCarCardButtonBase::NativeDestruct()
{
	Cards.Remove(this);
	Super::NativeDestruct();
}

void UCarCardButtonBase::SetCar(const FCarInfo& InCar, ECarCardTopText InTopText)
{
	Car = InCar;
	if (IsValid(TextRating)) { TextRating->SetText(InTopText == ECarCardTopText::SellPrice ? Car.GetSellPriceText() : Car.GetRatingText()); }
	if (IsValid(TextName))   { TextName->SetText(Car.CarName); }
	if (IsValid(ImageThumbnail) && !Car.Thumbnail.IsNull())
	{
		ImageThumbnail->SetBrushFromSoftTexture(Car.Thumbnail);
	}
}

void UCarCardButtonBase::SelectExclusive()
{
	if (!GetSelected())
	{
		SetIsSelected(true, false); // -> NativeOnSelected deselects the others
	}
}

void UCarCardButtonBase::NativeOnSelected(bool bBroadcast)
{
	Super::NativeOnSelected(bBroadcast);
	for (const TWeakObjectPtr<UCarCardButtonBase>& Other : Cards)
	{
		if (Other.IsValid() && Other.Get() != this && Other->GetSelected())
		{
			Other->SetSelectedInternal(false, false); // SetIsSelected(false) is ignored for non-toggleable buttons
		}
	}
	UpdateSelectionVisuals();
}

void UCarCardButtonBase::NativeOnDeselected(bool bBroadcast)
{
	Super::NativeOnDeselected(bBroadcast);
	UpdateSelectionVisuals();
}

void UCarCardButtonBase::UpdateSelectionVisuals()
{
	const bool bSelectedNow = GetSelected();
	if (IsValid(ImageSelectedBorder))
	{
		ImageSelectedBorder->SetVisibility(bSelectedNow ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
	if (IsValid(TextRating))
	{
		TextRating->SetColorAndOpacity(FSlateColor(bSelectedNow ? SelectedRatingColor : NormalRatingColor));
	}
}
