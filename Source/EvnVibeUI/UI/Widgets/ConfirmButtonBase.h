#pragma once

#include "CoreMinimal.h"
#include "UI/Widgets/DialogButtonBase.h"
#include "ConfirmButtonBase.generated.h"

class UTextBlock;

/** Filled popup button with a price: "Repair · $1,800 [E]". */
UCLASS(Abstract)
class EVNVIBEUI_API UConfirmButtonBase : public UDialogButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetPrice(double InPrice);

protected:
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UTextBlock> TextPrice;
};
