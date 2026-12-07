#include "StatUserWidget.h"
#include "UI/VMs/GarageVM.h"
#include "UI/Common/EvnMVVM.h"
#include "Components/TextBlock.h"

void UStatUserWidget::SetVM(UGarageVM* InVM)
{
	EvnMVVM::UnbindAll(VM, this);
	VM = InVM;
	EvnMVVM::BindAll(VM, this, [this] { Refresh(); });
}

void UStatUserWidget::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

/** 490272 -> "490,272", 1.47 -> "1.47". Comma every 3 digits, never culture-dependent. */
static FString FormatWithCommas(double Value, int32 Decimals)
{
	const bool bNegative = Value < 0.0;
	FString Number = FString::Printf(TEXT("%.*f"), Decimals, FMath::Abs(Value));

	FString IntPart = Number, FracPart;
	Number.Split(TEXT("."), &IntPart, &FracPart);

	FString Grouped;
	for (int32 Index = 0; Index < IntPart.Len(); ++Index)
	{
		if (Index > 0 && (IntPart.Len() - Index) % 3 == 0) Grouped.AppendChar(TEXT(','));
		Grouped.AppendChar(IntPart[Index]);
	}
	if (Decimals > 0) Grouped += TEXT(".") + FracPart;
	return bNegative ? TEXT("-") + Grouped : Grouped;
}

void UStatUserWidget::Refresh()
{
	if (!IsValid(VM) || !IsValid(TextValue)) return;

	switch (Stat)
	{
	case EGarageStat::Money:
		TextValue->SetText(FText::FromString(FormatWithCommas(VM->GetMoney(), 0)));
		break;
	case EGarageStat::Reputation:
		TextValue->SetText(FText::FromString(FormatWithCommas(VM->GetReputation(), 2)));
		break;
	case EGarageStat::Followers:
		TextValue->SetText(FText::FromString(FormatWithCommas(VM->GetFollowers(), 0)));
		break;
	}
}
