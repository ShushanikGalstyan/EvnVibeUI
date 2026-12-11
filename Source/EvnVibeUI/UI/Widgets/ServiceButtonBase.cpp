#include "ServiceButtonBase.h"
#include "UI/VMs/ServiceVM.h"
#include "UI/Common/EvnMVVM.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/WidgetSwitcher.h"

static FText FormatPercent(float V)
{
	FNumberFormattingOptions Opt; Opt.SetMaximumFractionalDigits(0);
	return FText::AsPercent(V, &Opt);
}

void UServiceButtonBase::SetVM(UServiceVM* InVM)
{
	EvnMVVM::UnbindAll(VM, this);
	VM = InVM;
	EvnMVVM::BindAll(VM, this, [this] { Refresh(); });
}

void UServiceButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!LabelText.IsEmpty() && IsValid(TextLabel)) { TextLabel->SetText(LabelText); }
	if (!SubLabelText.IsEmpty() && IsValid(TextSubLabel)) { TextSubLabel->SetText(SubLabelText); }
	if (IsValid(ImageIcon) && IsValid(IconBrush.GetResourceObject())) { ImageIcon->SetBrush(IconBrush); }
}

void UServiceButtonBase::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

void UServiceButtonBase::Refresh()
{
	if (!IsValid(VM)) { return; }
	if (IsValid(TextPrice))    { TextPrice->SetText(FText::AsNumber(VM->GetPrice())); }
	if (IsValid(TextPercent))  { TextPercent->SetText(FormatPercent(VM->GetPercent())); }
	if (IsValid(ProgressBarPercent)) { ProgressBarPercent->SetPercent(VM->GetPercent()); }
	if (IsValid(WidgetSwitcherStatus)) { WidgetSwitcherStatus->SetActiveWidgetIndex(VM->GetPercent() >= 1.f ? DoneStatusIndex : NormalStatusIndex); }
}

void UServiceButtonBase::SetLabel(const FText& InText)
{
	LabelText = InText;
	if (IsValid(TextLabel)) { TextLabel->SetText(InText); }
}

void UServiceButtonBase::SetSubLabel(const FText& InText)
{
	SubLabelText = InText;
	if (IsValid(TextSubLabel)) { TextSubLabel->SetText(InText); }
}
