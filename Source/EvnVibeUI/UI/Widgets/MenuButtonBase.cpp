#include "MenuButtonBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

TArray<TWeakObjectPtr<UMenuButtonBase>> UMenuButtonBase::MenuButtons;
UMenuButtonBase::FOnMenuButtonSelected UMenuButtonBase::OnAnyMenuButtonSelected;

UMenuButtonBase::UMenuButtonBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsSelectable(true);              // stays selected after click
	SetIsToggleable(false);             // clicking the selected one does not deselect it
	SetIsInteractableWhenSelected(true);
}

FText UMenuButtonBase::GetLabel() const
{
	if (!LabelText.IsEmpty()) { return LabelText; }
	return IsValid(TextLabel) ? TextLabel->GetText() : FText::GetEmpty();
}

void UMenuButtonBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	MenuButtons.RemoveAll([](const TWeakObjectPtr<UMenuButtonBase>& B) { return !B.IsValid(); });
	MenuButtons.AddUnique(this);
}

void UMenuButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!LabelText.IsEmpty() && IsValid(TextLabel)) { TextLabel->SetText(LabelText); }
	UpdateSelectionVisuals();
}

void UMenuButtonBase::NativeDestruct()
{
	MenuButtons.Remove(this);
	Super::NativeDestruct();
}

void UMenuButtonBase::NativeOnClicked()
{
	Super::NativeOnClicked();
	SelectExclusive();
}

void UMenuButtonBase::SelectExclusive()
{
	if (!GetSelected())
	{
		SetIsSelected(true, false); // -> NativeOnSelected deselects the others
	}
}

void UMenuButtonBase::NativeOnSelected(bool bBroadcast)
{
	Super::NativeOnSelected(bBroadcast);

	for (const TWeakObjectPtr<UMenuButtonBase>& Other : MenuButtons)
	{
		if (Other.IsValid() && Other.Get() != this && Other->GetSelected())
		{
			Other->SetSelectedInternal(false, false); // SetIsSelected(false) is ignored for non-toggleable buttons
		}
	}
	UpdateSelectionVisuals();
	OnAnyMenuButtonSelected.Broadcast(this);
}

void UMenuButtonBase::NativeOnDeselected(bool bBroadcast)
{
	Super::NativeOnDeselected(bBroadcast);
	UpdateSelectionVisuals();
}

void UMenuButtonBase::UpdateSelectionVisuals()
{
	const bool bIsSelectedNow = GetSelected();
	if (IsValid(ImageArrow))
	{
		ImageArrow->SetVisibility(bIsSelectedNow ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
	if (IsValid(TextLabel))
	{
		TextLabel->SetColorAndOpacity(FSlateColor(bIsSelectedNow ? SelectedTextColor : NormalTextColor));
	}
}

void UMenuButtonBase::SetLabel(const FText& InText)
{
	LabelText = InText;
	if (IsValid(TextLabel)) { TextLabel->SetText(InText); }
}
