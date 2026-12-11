#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/DataTable.h"
#include "CurrentBuildUserWidget.generated.h"

class UImage;
class UTextBlock;
class ULicensePlateUserWidget;
class UCarBuildVM;
class UWidgetSwitcher;
class UEditPlateNumberUserWidget;

/** Right panel "01 / YOUR CURRENT BUILD" */
UCLASS(Abstract)
class EVNVIBEUI_API UCurrentBuildUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetVM(UCarBuildVM* InVM);
	UFUNCTION(BlueprintPure) ULicensePlateUserWidget* GetLicensePlate() const { return LicensePlateUserWidget; }
	UFUNCTION(BlueprintPure) UEditPlateNumberUserWidget* GetEditPlateNumber() const { return EditPlateNumber; }
	/** Plate in the editor ("68 SF 569"); empty without the editor. */
	UFUNCTION(BlueprintPure) FString GetEditedPlate() const;

	/** Forwards the [P] input row to the license plate hint. */
	UFUNCTION(BlueprintCallable) void SetPlateEditAction(const FDataTableRowHandle& InAction);

	/** Switcher -> edit page (index 1), filled from the VM plate. */
	UFUNCTION(BlueprintCallable) void BeginPlateEdit();
	/** bSave writes the edited plate to the VM; switcher -> index 0. */
	UFUNCTION(BlueprintCallable) void EndPlateEdit(bool bSave);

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
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherPlate;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UEditPlateNumberUserWidget> EditPlateNumber;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextEditPlate;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextEquipeedPaint;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextPaint;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextInfo;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageRatingBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageDivider;

	// --- Indices in WidgetSwitcherPlate
	UPROPERTY(EditAnywhere, Category = "Plate", meta = (ClampMin = "0")) int32 LicensePlateIndex = 0;
	UPROPERTY(EditAnywhere, Category = "Plate", meta = (ClampMin = "0")) int32 EditPlateIndex = 1;
};
