#include "CarInfoUserWidget.h"
#include "CarInfo.h"
#include "CarStatRowUserWidget.h"
#include "Components/TextBlock.h"

#define LOCTEXT_NAMESPACE "CarInfo"

void UCarInfoUserWidget::SetCar(const FCarInfo& InCar, bool bEquipped, int32 InIndex)
{
	if (IsValid(TextHeader))
	{
		TextHeader->SetText(bEquipped
			? FText::Format(LOCTEXT("Equipped", "{0} / EQUIPPED VEHICLE"), FText::FromString(FString::Printf(TEXT("%02d"), InIndex + 1)))
			: LOCTEXT("Preview", "VEHICLE PREVIEW"));
	}
	if (IsValid(TextCarName)) TextCarName->SetText(FText::FromString(InCar.CarName.ToString().ToUpper()));
	if (IsValid(TextClass))   TextClass->SetText(InCar.GetClassText());
	if (IsValid(TextCountry))
	{
		// Without Tier the country is already in the class line ("CLASS C · DEU").
		TextCountry->SetText(InCar.Country);
		TextCountry->SetVisibility(InCar.Tier.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}
	if (IsValid(TextRating)) TextRating->SetText(InCar.GetRatingText());

	if (IsValid(HandlingStat))     HandlingStat->SetValue(FText::AsNumber(InCar.Handling), InCar.GetHandlingPercent());
	if (IsValid(TopSpeedStat))     TopSpeedStat->SetValue(InCar.GetTopSpeedText(), InCar.GetTopSpeedPercent());
	if (IsValid(AccelerationStat)) AccelerationStat->SetValue(InCar.GetAccelerationText(), InCar.GetAccelerationPercent());
	if (IsValid(BrakingStat))      BrakingStat->SetValue(FText::AsNumber(InCar.Braking), InCar.GetBrakingPercent());
	if (IsValid(DriftingStat))     DriftingStat->SetValue(FText::AsNumber(InCar.Drifting), InCar.GetDriftingPercent());
}

#undef LOCTEXT_NAMESPACE
