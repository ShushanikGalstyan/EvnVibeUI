#pragma once

#include "CoreMinimal.h"
#include "CarInfo.generated.h"

class UTexture2D;

/** One car's info for the Swap Car screen (right panel + collection card). */
USTRUCT(BlueprintType)
struct EVNVIBEUI_API FCarInfo
{
	GENERATED_BODY()

	// --- Identity
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car") FText CarName;           // "Lada Priora"
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car") FText Tier;              // "STARTER" (optional)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car") FText ClassLetter;       // "D"
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car", meta = (ClampMin = 0)) int32 Rating = 100;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car") FText Country;           // "RUS"
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car") bool bIsClassic = false; // CLASSIC tab
	/** Player owns this car: only owned cars are shown in Swap Car / Sell Car collections. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car") bool bIsOwned = true;
	/** Can be driven. Selling is blocked when this is the player's only usable vehicle. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car") bool bIsUsable = true;
	/** Money the player gets for selling this car (Sell Car screen). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Car", meta = (ClampMin = 0)) int32 SellPrice = 0;

	// --- Images
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Images") TSoftObjectPtr<UTexture2D> Thumbnail; // car image on the collection card

	// --- Stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = 0, ClampMax = 100)) int32 Handling = 70;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = 0, Units = "km/h")) float TopSpeedKmh = 174.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = 0, Units = "s")) float Acceleration0To100 = 9.6f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = 0, ClampMax = 100)) int32 Braking = 72;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = 0, ClampMax = 100)) int32 Drifting = 58;

	// Values of a full / empty bar.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stat Range", meta = (ClampMin = 1)) float MaxStat = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stat Range", meta = (ClampMin = 1)) float MaxTopSpeedKmh = 350.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stat Range") float BestAcceleration = 2.5f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stat Range") float WorstAcceleration = 15.f;

	/** "D 100" */
	FText GetRatingText() const;
	/** "$18,000 / SELL" */
	FText GetSellPriceText() const;
	/** "STARTER / CLASS D" when Tier is set, otherwise "CLASS C". Country is shown separately. */
	FText GetClassText() const;
	/** "174 km/h" / "9.6 s" */
	FText GetTopSpeedText() const;
	FText GetAccelerationText() const;

	/** 0..1 fill for the stat bars. Acceleration: faster (smaller) = fuller. */
	float GetHandlingPercent() const { return FMath::Clamp(Handling / MaxStat, 0.f, 1.f); }
	float GetTopSpeedPercent() const { return FMath::Clamp(TopSpeedKmh / MaxTopSpeedKmh, 0.f, 1.f); }
	float GetAccelerationPercent() const;
	float GetBrakingPercent() const  { return FMath::Clamp(Braking / MaxStat, 0.f, 1.f); }
	float GetDriftingPercent() const { return FMath::Clamp(Drifting / MaxStat, 0.f, 1.f); }
};
