#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "Styling/SlateBrush.h"
#include "ServiceButtonBase.generated.h"

class UImage;
class UTextBlock;
class UProgressBar;
class UServiceVM;
class UWidgetSwitcher;

/** REPAIR / CAR WASH (price + percentage + progress line) */
UCLASS(Abstract)
class EVNVIBEUI_API UServiceButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetLabel(const FText& InText);
	UFUNCTION(BlueprintCallable) void SetSubLabel(const FText& InText);
	UFUNCTION(BlueprintCallable) void SetVM(UServiceVM* InVM);

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeDestruct() override;
	void Refresh();

	UPROPERTY(Transient, BlueprintReadOnly) TObjectPtr<UServiceVM> VM;

	UPROPERTY(Transient) FText LabelText;
	UPROPERTY(Transient) FText SubLabelText;
	/** Empty -> the widget keeps what is set in the WBP. */
	UPROPERTY(EditAnywhere, Category = "Service") FSlateBrush IconBrush;

	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextLabel;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextSubLabel;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextPrice;
	UPROPERTY(meta = (BindWidget))         TObjectPtr<UTextBlock> TextPercent;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UProgressBar> ProgressBarPercent;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageIcon;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageCoin;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageBackground;

	/** Index 0 = percent < 100, index 1 = percent is 100. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherStatus;

	// --- Indices in WidgetSwitcherStatus
	UPROPERTY(EditAnywhere, Category = "Service", meta = (ClampMin = "0")) int32 NormalStatusIndex = 0;
	UPROPERTY(EditAnywhere, Category = "Service", meta = (ClampMin = "0")) int32 DoneStatusIndex = 1;
};
