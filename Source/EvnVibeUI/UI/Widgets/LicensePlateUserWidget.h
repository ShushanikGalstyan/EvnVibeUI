#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/DataTable.h"
#include "LicensePlateUserWidget.generated.h"

class UImage;
class UTextBlock;
class UEditableText;
class UCarBuildVM;
class UKeyHintUserWidget;

/** Common input: license plate field */
UCLASS(Abstract)
class EVNVIBEUI_API ULicensePlateUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetVM(UCarBuildVM* InVM);
	UFUNCTION(BlueprintCallable) void BeginEdit();
	UFUNCTION(BlueprintCallable) void SetEditAction(const FDataTableRowHandle& InAction);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;
	void Refresh();

	UFUNCTION() void HandleCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	UPROPERTY(EditAnywhere, Category = "Plate") int32 MaxLength = 10;

	UPROPERTY(Transient) TObjectPtr<UCarBuildVM> VM;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextPlate;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UEditableText> EditableTextPlate;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextCountryCode;
	/** "[P]  Edit" hint (KeyHint filled from the EditPlate input action). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> EditKey;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageFlag;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImagePlateBackground;
};
