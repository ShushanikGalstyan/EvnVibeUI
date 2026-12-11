#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StatUserWidget.generated.h"

class UImage;
class UTextBlock;
class UGarageVM;

UENUM(BlueprintType)
enum class EGarageStat : uint8 { Money, Reputation, Followers };

/** MONEY / REPUTATION / FOLLOWERS box */
UCLASS(Abstract)
class EVNVIBEUI_API UStatUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetVM(UGarageVM* InVM);

protected:
	virtual void NativeDestruct() override;
	void Refresh();

	UPROPERTY(EditAnywhere, Category = "Stat") EGarageStat Stat = EGarageStat::Money;

	UPROPERTY(Transient) TObjectPtr<UGarageVM> VM;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextTitle;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextValue;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageIcon;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;
};
