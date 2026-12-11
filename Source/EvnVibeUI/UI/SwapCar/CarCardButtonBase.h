#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "CarInfo.h"
#include "CarCardButtonBase.generated.h"

class UImage;
class UTextBlock;

/** What the card shows above the thumbnail. */
UENUM(BlueprintType)
enum class ECarCardTopText : uint8
{
	Rating,    // "D 100"        (Swap Car)
	SellPrice  // "$18,000 / SELL" (Sell Car)
};

/**
 * Collection card: "D 100" / thumbnail / "Lada Priora". Orange frame + rating while selected.
 * Only one card is selected at a time: selecting one deselects every other live card (static Cards list).
 */
UCLASS(Abstract)
class EVNVIBEUI_API UCarCardButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UCarCardButtonBase(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable) void SetCar(const FCarInfo& InCar, ECarCardTopText InTopText = ECarCardTopText::Rating);
	UFUNCTION(BlueprintPure) const FCarInfo& GetCar() const { return Car; }

	/** Selects this card and deselects all the others. */
	UFUNCTION(BlueprintCallable) void SelectExclusive();

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeOnSelected(bool bBroadcast) override;
	virtual void NativeOnDeselected(bool bBroadcast) override;

	void UpdateSelectionVisuals();

	/** All live car cards. */
	static TArray<TWeakObjectPtr<UCarCardButtonBase>> Cards;

	UPROPERTY(Transient) FCarInfo Car;

	UPROPERTY(EditAnywhere, Category = "Card") FLinearColor SelectedRatingColor = FLinearColor(FColor(0xFF, 0x60, 0x1C)); // #FF601C
	UPROPERTY(EditAnywhere, Category = "Card") FLinearColor NormalRatingColor   = FLinearColor(FColor(0xC6, 0xC6, 0xC6)); // #C6C6C6

	/** Top line: rating or sell price (orange while selected). */
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextRating;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextName;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageThumbnail;
	/** Top line: rating or sell price (orange while selected). */
	/** Orange frame, visible only while selected. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageSelectedBorder;
};
