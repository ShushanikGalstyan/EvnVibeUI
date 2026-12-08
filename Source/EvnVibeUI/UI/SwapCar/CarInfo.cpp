#include "CarInfo.h"

#define LOCTEXT_NAMESPACE "CarInfo"

FText FCarInfo::GetRatingText() const
{
	return FText::Format(LOCTEXT("Rating", "{0} {1}"), ClassLetter, FText::AsNumber(Rating));
}

FText FCarInfo::GetClassText() const
{
	if (!Tier.IsEmpty())
	{
		return FText::Format(LOCTEXT("ClassTier", "{0} / CLASS {1}"), Tier, ClassLetter);
	}
	return FText::Format(LOCTEXT("ClassCountry", "CLASS {0} · {1}"), ClassLetter, Country);
}

FText FCarInfo::GetTopSpeedText() const
{
	return FText::Format(LOCTEXT("TopSpeed", "{0} km/h"), FText::AsNumber(FMath::RoundToInt(TopSpeedKmh)));
}

FText FCarInfo::GetAccelerationText() const
{
	FNumberFormattingOptions Opts;
	Opts.MinimumFractionalDigits = 1;
	Opts.MaximumFractionalDigits = 1;
	return FText::Format(LOCTEXT("Accel", "{0} s"), FText::AsNumber(Acceleration0To100, &Opts));
}

float FCarInfo::GetAccelerationPercent() const
{
	return FMath::Clamp((WorstAcceleration - Acceleration0To100) / (WorstAcceleration - BestAcceleration), 0.f, 1.f);
}

#undef LOCTEXT_NAMESPACE
