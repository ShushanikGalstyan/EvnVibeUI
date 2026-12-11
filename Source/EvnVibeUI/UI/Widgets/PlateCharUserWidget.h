#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlateCharUserWidget.generated.h"

class UTextBlock;
class UWidget;

/** One editable plate character (WBP_PlateNumber): ↑ / char / underline / ↓ */
UCLASS(Abstract)
class EVNVIBEUI_API UPlateCharUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetChar(TCHAR InChar);
	TCHAR GetChar() const { return Char; }
	/** Cycles 0-9 (digit) or A-Z (letter). */
	UFUNCTION(BlueprintCallable) void Change(int32 Dir);
	UFUNCTION(BlueprintCallable) void SetSelected(bool bInSelected);

	/** true = A-Z, false = 0-9 */
	UPROPERTY(EditAnywhere, Category = "Plate") bool bIsLetter = false;

protected:
	virtual void NativeOnInitialized() override;
	void ApplyChar();
	const FString& GetAllowedChars() const { return bIsLetter ? LetterChars : DigitChars; }

	TCHAR Char = TEXT('0');

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextNum;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidget> SizeBoxUp;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidget> SizeBoxDown;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidget> ImageLine;

	// --- Allowed characters, in the order of the arrows
	UPROPERTY(EditAnywhere, Category = "Plate") FString DigitChars = TEXT("0123456789");
	UPROPERTY(EditAnywhere, Category = "Plate") FString LetterChars = TEXT("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
};
