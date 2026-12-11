#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EditPlateNumberUserWidget.generated.h"

class UTextBlock;
class UImage;
class UPlateCharUserWidget;

/** Per-character plate editor (WBP_EditPlateNumber), format "68 SF 569". */
UCLASS(Abstract)
class EVNVIBEUI_API UEditPlateNumberUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** "68 SF 569" -> characters; selection goes to the first one. */
	UFUNCTION(BlueprintCallable) void SetPlate(const FString& InPlate);
	/** Characters -> "68 SF 569". */
	UFUNCTION(BlueprintPure) FString GetPlate() const;
	UFUNCTION(BlueprintCallable) void SetCountryCode(const FText& InCode);
	/** ← / → */
	UFUNCTION(BlueprintCallable) void MoveSelection(int32 Dir);
	/** ↑ (+1) / ↓ (-1) */
	UFUNCTION(BlueprintCallable) void ChangeSelected(int32 Dir);

protected:
	virtual void NativeOnInitialized() override;
	TArray<UPlateCharUserWidget*> GetChars() const;
	void UpdateSelection();

	int32 SelectedIndex = 0;

	UPROPERTY(meta = (BindWidget)) TObjectPtr<UPlateCharUserWidget> PlateNumber1;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UPlateCharUserWidget> PlateNumber2;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UPlateCharUserWidget> PlateLetter1;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UPlateCharUserWidget> PlateLetter2;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UPlateCharUserWidget> PlateNumber3;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UPlateCharUserWidget> PlateNumber4;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UPlateCharUserWidget> PlateNumber5;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextCountryCode;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageFlag;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImagePlateBackground;

	// --- Format
	/** A space is written before these characters: "68 SF 569". */
	UPROPERTY(EditAnywhere, Category = "Plate") TArray<int32> GroupStarts = { 2, 4 };
};
