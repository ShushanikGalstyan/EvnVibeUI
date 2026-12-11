#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CarInfo.h"
#include "CarInfoUserWidget.generated.h"

class UTextBlock;

class UCarStatRowUserWidget;

/** Right panel: "01 / EQUIPPED VEHICLE" or "VEHICLE PREVIEW", name, class, rating, 5 stat rows. */
UCLASS(Abstract)
class EVNVIBEUI_API UCarInfoUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** bEquipped: header "01 / EQUIPPED VEHICLE" (InIndex is 0-based) instead of "VEHICLE PREVIEW". */
	UFUNCTION(BlueprintCallable) void SetCar(const FCarInfo& InCar, bool bEquipped, int32 InIndex);

	/** Same, with any header text ("01 / SELECTED VEHICLE"). */
	UFUNCTION(BlueprintCallable) void SetCarWithHeader(const FCarInfo& InCar, const FText& InHeader);

protected:
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextHeader;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextCarName;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextClass;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextCountry;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextRating;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarStatRowUserWidget> HandlingStat;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarStatRowUserWidget> TopSpeedStat;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarStatRowUserWidget> AccelerationStat;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarStatRowUserWidget> BrakingStat;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCarStatRowUserWidget> DriftingStat;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText EquippedHeaderFormat = NSLOCTEXT("CarInfo", "Equipped", "{0} / EQUIPPED VEHICLE");
	UPROPERTY(EditAnywhere, Category = "Texts") FText PreviewHeaderText = NSLOCTEXT("CarInfo", "Preview", "VEHICLE PREVIEW");
};
