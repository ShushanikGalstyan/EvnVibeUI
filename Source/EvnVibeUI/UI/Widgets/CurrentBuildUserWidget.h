#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CurrentBuildUserWidget.generated.h"

class UImage;
class UTextBlock;
class ULicensePlateUserWidget;
class UCarBuildVM;

/** Right panel "01 / YOUR CURRENT BUILD" */
UCLASS(Abstract)
class EVNVIBEUI_API UCurrentBuildUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetVM(UCarBuildVM* InVM);
	ULicensePlateUserWidget* GetLicensePlate() const { return LicensePlateUserWidget; }

protected:
	virtual void NativeDestruct() override;
	void Refresh();

	UPROPERTY(Transient) TObjectPtr<UCarBuildVM> VM;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextBuildIndex;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextCarName;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextCarClass;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextCountry;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextRating;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextLicensePlateTitle;
	UPROPERTY(meta = (BindWidgetOptional))         TObjectPtr<ULicensePlateUserWidget> LicensePlateUserWidget;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageRatingBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageDivider;
};
