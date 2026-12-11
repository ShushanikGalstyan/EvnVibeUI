#include "TabButtonBase.h"
#include "Components/TextBlock.h"

UTabButtonBase::UTabButtonBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsSelectable(true);
	SetIsToggleable(false); // clicking the active tab keeps it active
}

void UTabButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!LabelText.IsEmpty() && IsValid(TextLabel)) { TextLabel->SetText(LabelText); }
	UpdateVisuals();
}

void UTabButtonBase::SetTabActive(bool bInActive)
{
	bTabActive = bInActive;
	UpdateVisuals();
}

void UTabButtonBase::UpdateVisuals()
{
	if (GetSelected() != bTabActive)
	{
		SetSelectedInternal(bTabActive, false, false); // no sound / no broadcast
	}
}

void UTabButtonBase::SetLabel(const FText& InText)
{
	LabelText = InText;
	if (IsValid(TextLabel)) { TextLabel->SetText(InText); }
}
