#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "UI/Customize/PaintColor.h"
#include "ColorSwatchButtonBase.generated.h"

class UImage;
class UTextBlock;
class UWidgetSwitcher;

/** Color swatch: color rectangle + name under it; selected = orange border + check mark. */
UCLASS(Abstract)
class EVNVIBEUI_API UColorSwatchButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UColorSwatchButtonBase(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable) void SetPaintColor(const FPaintColor& InColor, int32 InIndex);
	UFUNCTION(BlueprintPure) const FPaintColor& GetPaintColor() const { return PaintColor; }
	UFUNCTION(BlueprintPure) int32 GetIndex() const { return Index; }
	/** Selected look without broadcasting a click. */
	UFUNCTION(BlueprintCallable) void SetSwatchSelected(bool bInSelected);

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnSelected(bool bBroadcast) override;
	virtual void NativeOnDeselected(bool bBroadcast) override;
	void UpdateVisuals();

	UPROPERTY(EditAnywhere, Category = "Swatch") FPaintColor PaintColor;
	UPROPERTY(Transient) int32 Index = INDEX_NONE;

	/** Color rectangle (tinted with PaintColor.Color; the Custom swatch keeps its own brush). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageSwatch;
	/** 0 = ImageSwatch (plain color), 1 = ImageCustom (Custom swatch). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherSwatch;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageSelectedBorder;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageCheck;
	/** "Graphite" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextName;

	// --- Indices in WidgetSwitcherSwatch
	UPROPERTY(EditAnywhere, Category = "Swatch", meta = (ClampMin = "0")) int32 ColorSwatchIndex = 0;
	UPROPERTY(EditAnywhere, Category = "Swatch", meta = (ClampMin = "0")) int32 CustomSwatchIndex = 1;
};
