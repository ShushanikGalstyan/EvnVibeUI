#include "ColorSwatchButtonBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"

UColorSwatchButtonBase::UColorSwatchButtonBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsSelectable(true);
	SetIsToggleable(false);
}

void UColorSwatchButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	SetPaintColor(PaintColor, Index);
}

void UColorSwatchButtonBase::SetPaintColor(const FPaintColor& InColor, int32 InIndex)
{
	PaintColor = InColor;
	Index = InIndex;
	if (IsValid(TextName)) { TextName->SetText(PaintColor.Name); }
	if (IsValid(WidgetSwitcherSwatch)) { WidgetSwitcherSwatch->SetActiveWidgetIndex(PaintColor.bIsCustom ? CustomSwatchIndex : ColorSwatchIndex); }
	if (IsValid(ImageSwatch) && !PaintColor.bIsCustom) { ImageSwatch->SetColorAndOpacity(PaintColor.Color); }
	UpdateVisuals();
}

void UColorSwatchButtonBase::SetSwatchSelected(bool bInSelected)
{
	if (GetSelected() != bInSelected) { SetSelectedInternal(bInSelected, false, false); }
	UpdateVisuals();
}

void UColorSwatchButtonBase::NativeOnSelected(bool bBroadcast)
{
	Super::NativeOnSelected(bBroadcast);
	UpdateVisuals();
}

void UColorSwatchButtonBase::NativeOnDeselected(bool bBroadcast)
{
	Super::NativeOnDeselected(bBroadcast);
	UpdateVisuals();
}

void UColorSwatchButtonBase::UpdateVisuals()
{
	const ESlateVisibility Vis = GetSelected() ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden;
	if (IsValid(ImageSelectedBorder)) { ImageSelectedBorder->SetVisibility(Vis); }
	if (IsValid(ImageCheck))          { ImageCheck->SetVisibility(Vis); }
}
