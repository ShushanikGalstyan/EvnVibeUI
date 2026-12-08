#include "ConfirmButtonBase.h"
#include "UI/Common/EvnFormat.h"
#include "Components/TextBlock.h"
#include "Components/HorizontalBox.h"

void UConfirmButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	UpdatePriceVisibility();
}

void UConfirmButtonBase::SetPrice(double InPrice)
{
	bHasPrice = true;
	if (IsValid(TextPrice))
	{
		TextPrice->SetText(FText::FromString(EvnFormat::Money(InPrice)));
	}
	UpdatePriceVisibility();
}

void UConfirmButtonBase::ClearPrice()
{
	bHasPrice = false;
	UpdatePriceVisibility();
}

void UConfirmButtonBase::UpdatePriceVisibility()
{
	if (IsValid(HorizontalBoxPrice))
	{
		HorizontalBoxPrice->SetVisibility(bHasPrice ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	}
}
