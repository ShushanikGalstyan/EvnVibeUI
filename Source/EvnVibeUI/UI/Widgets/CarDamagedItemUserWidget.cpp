#include "CarDamagedItemUserWidget.h"
#include "Components/TextBlock.h"

#define LOCTEXT_NAMESPACE "CarDamagedItem"

void UCarDamagedItemUserWidget::SetCar(const FText& InCarName, int32 InPercent)
{
	if (IsValid(TextCarName)) TextCarName->SetText(InCarName);
	if (IsValid(TextHPInfo))  TextHPInfo->SetText(FText::Format(LOCTEXT("HP", "{0}% HP"), FText::AsNumber(FMath::Clamp(InPercent, 0, 100))));
}

#undef LOCTEXT_NAMESPACE
