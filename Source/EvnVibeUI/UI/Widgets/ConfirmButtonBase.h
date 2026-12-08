#pragma once

#include "CoreMinimal.h"
#include "UI/Widgets/DialogButtonBase.h"
#include "ConfirmButtonBase.generated.h"

class UTextBlock;
class UHorizontalBox;

/** Filled popup button with a price: "Repair · $1,800 [E]". The price box is shown only after SetPrice(). */
UCLASS(Abstract)
class EVNVIBEUI_API UConfirmButtonBase : public UDialogButtonBase
{
	GENERATED_BODY()

public:
	/** Sets the price and shows HorizontalBoxPrice. */
	UFUNCTION(BlueprintCallable) void SetPrice(double InPrice);

	/** Hides HorizontalBoxPrice (Collapsed). */
	UFUNCTION(BlueprintCallable) void ClearPrice();

protected:
	virtual void NativePreConstruct() override;

	void UpdatePriceVisibility();

	bool bHasPrice = false;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextPrice;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UHorizontalBox> HorizontalBoxPrice;
};
