#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GlobalHeaderUserWidget.generated.h"

class UImage;
class UTextBlock;
class UGarageVM;
class UStatUserWidget;

/** Top bar: screen title ("GARAGE" / "SWAP CAR") + MONEY / REPUTATION / FOLLOWERS. */
UCLASS(Abstract)
class EVNVIBEUI_API UGlobalHeaderUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Feeds the three stat boxes. */
	UFUNCTION(BlueprintCallable) void SetVM(UGarageVM* InVM);

	UFUNCTION(BlueprintCallable) void SetTitle(const FText& InTitle);
	UFUNCTION(BlueprintPure) const FText& GetTitle() const { return Title; }

protected:
	virtual void NativePreConstruct() override;

	/** Set per instance in the Designer ("GARAGE", "SWAP CAR", ...). */
	UPROPERTY(EditAnywhere, Category = "Header") FText Title;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextTitle;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageHeaderBackground;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UStatUserWidget> MoneyStatUserWidget;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UStatUserWidget> ReputationStatUserWidget;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UStatUserWidget> FollowersStatUserWidget;
};
