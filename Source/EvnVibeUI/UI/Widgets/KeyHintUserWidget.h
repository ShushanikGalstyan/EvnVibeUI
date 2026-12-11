#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/DataTable.h"
#include "KeyHintUserWidget.generated.h"

class UTextBlock;

/** "[E]  Select" */
UCLASS(Abstract)
class EVNVIBEUI_API UKeyHintUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Fills "[KEY]" + action name from a CommonUI input action row. */
	UFUNCTION(BlueprintCallable) void SetInputAction(const FDataTableRowHandle& InAction);
	UFUNCTION(BlueprintCallable) void SetActionText(const FText& InText);
	UFUNCTION(BlueprintPure) static FText GetKeyboardKeyText(const FDataTableRowHandle& InAction);

protected:
	/** KeyText / ActionText -> text blocks (empty ones are skipped). */
	void ApplyTexts();
	virtual void NativePreConstruct() override;

	UPROPERTY(EditAnywhere, Category = "Hint") FDataTableRowHandle InputAction;
	UPROPERTY(EditAnywhere, Category = "Hint") FText KeyText;
	UPROPERTY(EditAnywhere, Category = "Hint") FText ActionText;

	UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TextKey;
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TextAction;
};
