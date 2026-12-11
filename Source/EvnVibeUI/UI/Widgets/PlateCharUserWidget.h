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
	void Change(int32 Dir);
	void SetSelected(bool bInSelected);

	/** true = A-Z, false = 0-9 */
	UPROPERTY(EditAnywhere, Category = "Plate") bool bIsLetter = false;

protected:
	virtual void NativeOnInitialized() override;
	void ApplyChar();

	TCHAR Char = TEXT('0');

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextNum;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidget> SizeBoxUp;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidget> SizeBoxDown;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidget> ImageLine;
};
