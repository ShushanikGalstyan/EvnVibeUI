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

void UServiceButtonBase::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

void UServiceButtonBase::Refresh()
{
	if (!VM) return;
	if (TextPrice)    TextPrice->SetText(FText::AsNumber(VM->GetPrice()));
	if (TextPercent)  TextPercent->SetText(FormatPercent(VM->GetPercent()));
	if (ProgressBarPercent) ProgressBarPercent->SetPercent(VM->GetPercent());
	if (WidgetSwitcherStatus) WidgetSwitcherStatus->SetActiveWidgetIndex(VM->GetPercent() >= 1.f ? 1 : 0);
}
