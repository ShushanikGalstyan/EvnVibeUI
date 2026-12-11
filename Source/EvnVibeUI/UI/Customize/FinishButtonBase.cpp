#include "FinishButtonBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

UFinishButtonBase::UFinishButtonBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsSelectable(true);
	SetIsToggleable(false);
}

void UFinishButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (IsValid(TextLabel)) { TextLabel->SetText(FText::FromString(PaintFinish::GetDisplayName(Finish).ToString().ToUpper())); }
	UpdateVisuals();
}

void UFinishButtonBase::SetFinishSelected(bool bInSelected)
{
	if (GetSelected() != bInSelected) { SetSelectedInternal(bInSelected, false, false); }
	UpdateVisuals();
}

void UFinishButtonBase::NativeOnSelected(bool bBroadcast)
{
	Super::NativeOnSelected(bBroadcast);
	UpdateVisuals();
}

void UFinishButtonBase::NativeOnDeselected(bool bBroadcast)
{
	Super::NativeOnDeselected(bBroadcast);
	UpdateVisuals();
}

void UFinishButtonBase::UpdateVisuals()
{
	const bool bSel = GetSelected();
	if (IsValid(ImageSelected)) { ImageSelected->SetVisibility(bSel ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden); }
	if (IsValid(TextLabel))     { TextLabel->SetColorAndOpacity(bSel ? SelectedTextColor : NormalTextColor); }
}
