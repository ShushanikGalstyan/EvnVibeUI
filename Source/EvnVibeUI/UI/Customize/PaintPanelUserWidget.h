#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/Customize/PaintColor.h"
#include "UI/Customize/PaintFinish.h"
#include "PaintPanelUserWidget.generated.h"

class UTextBlock;
class UHorizontalBox;
class UWidgetSwitcher;
class UFinishButtonBase;
class UColorSwatchButtonBase;
class UDialogButtonBase;

/**
 * PAINT tab: FINISH (Solid / Metallic / Matte / Pearl) + COLOR swatches + EQUIPPED panel (Reset / Paint equipped).
 * Selecting a finish / color only previews it; "Equip paint" makes it the equipped paint, Reset returns to it.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UPaintPanelUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPaintPanelUserWidget(const FObjectInitializer& ObjectInitializer);
	/** A / D: move the color selection. */
	UFUNCTION(BlueprintCallable) void Browse(int32 Direction);
	/** E: Custom swatch -> asks for the color picker; any other swatch -> equips the previewed paint. */
	UFUNCTION(BlueprintCallable) void ConfirmSelected();
	/** Color picked in the custom color popup. */
	UFUNCTION(BlueprintCallable) void SetCustomColor(const FLinearColor& InColor);

	UFUNCTION(BlueprintPure) FLinearColor GetPreviewColor() const;
	UFUNCTION(BlueprintPure) EPaintFinish GetPreviewFinish() const { return PreviewFinish; }
	UFUNCTION(BlueprintPure) UWidget* GetSelectedSwatch() const;

	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnPaintChanged, const FLinearColor&, EPaintFinish);
	/** Preview color / finish changed (apply to the car material). */
	FOnPaintChanged OnPaintPreview;
	/** Paint equipped. */
	FOnPaintChanged OnPaintEquipped;

	DECLARE_MULTICAST_DELEGATE(FOnCustomColorRequested);
	FOnCustomColorRequested OnCustomColorRequested;

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;

	void BuildSwatches();
	void SelectColor(int32 InIndex);
	void SelectFinish(EPaintFinish InFinish);
	void EquipPreview();
	void ResetToEquipped();
	void Refresh();
	/** Refresh + OnPaintPreview. */
	void RefreshAndPreview();
	FText GetPaintName(int32 InColorIndex, EPaintFinish InFinish) const;

	/** Swatches, left to right. Empty -> default palette (Arctic ... Custom). */
	UPROPERTY(EditAnywhere, Category = "Paint") TArray<FPaintColor> Colors;
	/** Swatch WBP (set in the BP). */
	UPROPERTY(EditAnywhere, Category = "Paint") TSubclassOf<UColorSwatchButtonBase> SwatchClass;

	UPROPERTY(EditAnywhere, Category = "Paint") int32 EquippedColorIndex = 2; // Graphite
	UPROPERTY(EditAnywhere, Category = "Paint") EPaintFinish EquippedFinish = EPaintFinish::Metallic;
	FLinearColor EquippedCustomColor = FLinearColor::White;

	int32 PreviewColorIndex = 2;
	EPaintFinish PreviewFinish = EPaintFinish::Metallic;
	FLinearColor PreviewCustomColor = FLinearColor::White;

	UPROPERTY(Transient) TArray<TObjectPtr<UColorSwatchButtonBase>> Swatches;

	// --- Widgets
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UFinishButtonBase> FinishSolid;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UFinishButtonBase> FinishMetallic;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UFinishButtonBase> FinishMatte;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UFinishButtonBase> FinishPearl;
	/** Swatches are created here from Colors. */
	UPROPERTY(meta = (BindWidget)) TObjectPtr<UHorizontalBox> HorizontalBoxColors;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherPaint;
	/** "Graphite Metallic" (previewed paint). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextPaintName;
	/** "Current finish · Graphite Metallic" (equipped paint). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextCurrentFinish;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UDialogButtonBase> ResetButtonBase;
	/** "Paint equipped ✓" (disabled) / "Equip paint". */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UDialogButtonBase> EquipButtonBase;

private:
	TArray<UFinishButtonBase*> GetFinishButtons() const;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText PaintNameFormat = NSLOCTEXT("PaintPanel", "PaintName", "{0} {1}");
	UPROPERTY(EditAnywhere, Category = "Texts") FText CurrentFinishFormat = NSLOCTEXT("PaintPanel", "CurrentFinish", "Current finish · {0}");
	UPROPERTY(EditAnywhere, Category = "Texts") FText EquippedText = NSLOCTEXT("PaintPanel", "Equipped", "Paint equipped");
	UPROPERTY(EditAnywhere, Category = "Texts") FText EquipText = NSLOCTEXT("PaintPanel", "Equip", "Equip paint");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ResetText = NSLOCTEXT("PaintPanel", "Reset", "Reset");

	// --- Look
	UPROPERTY(EditAnywhere, Category = "Paint") float SwatchPadding = 3.f;
};
