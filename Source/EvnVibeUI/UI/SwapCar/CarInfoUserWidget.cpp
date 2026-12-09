#include "CarInfoUserWidget.h"
#include "CarInfo.h"
#include "CarStatRowUserWidget.h"
#include "Components/TextBlock.h"

#define LOCTEXT_NAMESPACE "CarInfo"

void UCarInfoUserWidget::SetCar(const FCarInfo& InCar, bool bEquipped, int32 InIndex)
{
	SetCarWithHeader(InCar, bEquipped
		? FText::Format(LOCTEXT("Equipped", "{0} / EQUIPPED VEHICLE"), FText::FromString(FString::Printf(TEXT("%02d"), InIndex + 1)))
		: LOCTEXT("Preview", "VEHICLE PREVIEW"));
}

void UCarInfoUserWidget::SetCarWithHeader(const FCarInfo& InCar, const FText& InHeader)
{
	if (IsValid(TextHeader)) TextHeader->SetText(InHeader);
	if (IsValid(TextCarName)) TextCarName->SetText(FText::FromString(InCar.CarName.ToString().ToUpper()));
	if (IsValid(TextClass))   TextClass->SetText(InCar.GetClassText());
	if (IsValid(TextCountry))
	{
		TextCountry->SetText(InCar.Country);
	}
	if (IsValid(TextRating)) TextRating->SetText(InCar.GetRatingText());

	if (IsValid(HandlingStat))     HandlingStat->SetValue(FText::AsNumber(InCar.Handling), InCar.GetHandlingPercent());
	if (IsValid(TopSpeedStat))     TopSpeedStat->SetValue(InCar.GetTopSpeedText(), InCar.GetTopSpeedPercent());
	if (IsValid(AccelerationStat)) AccelerationStat->SetValue(InCar.GetAccelerationText(), InCar.GetAccelerationPercent());
	if (IsValid(BrakingStat))      BrakingStat->SetValue(FText::AsNumber(InCar.Braking), InCar.GetBrakingPercent());
	if (IsValid(DriftingStat))     DriftingStat->SetValue(FText::AsNumber(InCar.Drifting), InCar.GetDriftingPercent());
}

#undef LOCTEXT_NAMESPACE
