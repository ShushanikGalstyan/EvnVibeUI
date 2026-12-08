#include "ConfirmButtonBase.h"
#include "UI/Common/EvnFormat.h"
#include "Components/TextBlock.h"

void UConfirmButtonBase::SetPrice(double InPrice)
{
	if (IsValid(TextPrice))
	{
		TextPrice->SetText(FText::FromString(EvnFormat::Money(InPrice)));
	}
}
