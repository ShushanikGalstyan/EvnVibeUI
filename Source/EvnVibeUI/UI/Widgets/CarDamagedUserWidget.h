#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CarDamagedUserWidget.generated.h"

class UVerticalBox;
class UCarDamagedItemUserWidget;

/**
 * Bordered list of damaged cars; one CarDamagedItem per car ("Lada Priora · 0% HP").
 * Collapsed while the list is empty.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UCarDamagedUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void ClearItems();
	/** InPercent is 0..100. */
	UFUNCTION(BlueprintCallable) void AddItem(const FText& InCarName, int32 InPercent);
	UFUNCTION(BlueprintPure) int32 GetItemCount() const;

protected:
	/** Item WBP; falls back to /Game/UI/SwapCar/WBP_CarDamageItem. */
	UPROPERTY(EditAnywhere, Category = "Car Damaged") TSubclassOf<UCarDamagedItemUserWidget> ItemClass;

	UPROPERTY(meta = (BindWidget)) TObjectPtr<UVerticalBox> VerticalBoxItems;

private:
	void UpdateVisibility();
};
