#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CustomColorPopupUserWidget.generated.h"

class UImage;
class USlider;
class UDialogButtonBase;
class UTexture2D;

/**
 * "Choose a custom color" popup: saturation / value square + hue bar + selected color.
 * Cancel [Esc] closes it, Preview color [E] sends the color to the paint panel.
 * The owner screen routes E / ESC here while the popup is open.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UCustomColorPopupUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Start color. Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void SetColor(const FLinearColor& InColor);
	UFUNCTION(BlueprintPure) FLinearColor GetColor() const;

	UFUNCTION(BlueprintCallable) void Confirm();
	UFUNCTION(BlueprintCallable) void Cancel();

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnColorPicked, const FLinearColor&);
	FOnColorPicked OnColorPicked;

	DECLARE_MULTICAST_DELEGATE(FOnPopupClosed);
	FOnPopupClosed OnClosed;

protected:
	/** Deactivate + OnClosed. */
	void Close();
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	/** true if the mouse is over the SV square; updates Saturation / Value. */
	bool PickSaturationValue(const FVector2D& InScreenPos);
	UFUNCTION() void HandleHueChanged(float InValue);
	void Refresh();
	/** Builds the runtime gradient textures (no texture assets needed). */
	void CreateGradientTextures();
	/** SV square: white -> pure hue (left -> right), darkened to black (top -> bottom). */
	void UpdateSVTexture();
	void UpdateMarker();

	/** 0..1 */
	UPROPERTY(EditAnywhere, Category = "Color", meta = (ClampMin = "0", ClampMax = "1")) float Hue = 0.58f;
	UPROPERTY(EditAnywhere, Category = "Color", meta = (ClampMin = "0", ClampMax = "1")) float Saturation = 0.7f;
	UPROPERTY(EditAnywhere, Category = "Color", meta = (ClampMin = "0", ClampMax = "1")) float Value = 0.95f;

	bool bDraggingSV = false;
	float BuiltHue = -1.f;
	FVector2D LastSVSize = FVector2D::ZeroVector;


	UPROPERTY(Transient) TObjectPtr<UTexture2D> SVTexture;
	UPROPERTY(Transient) TObjectPtr<UTexture2D> HueTexture;
	TArray<FColor> SVPixels;

	/** Saturation / value square; tinted with the pure hue (put white->clear and clear->black gradients over it). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageSaturationValue;
	/** Small circle; top-left aligned inside the square's overlay, moved with a render translation. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageSVMarker;
	/** Hue bar 0..1. */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<USlider> SliderHue;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UImage> ImageSelectedColor;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UDialogButtonBase> CancelButtonBase;
	/** "Preview color [E]" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UDialogButtonBase> ConfirmButtonBase;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText CancelText = NSLOCTEXT("CustomColorPopup", "Cancel", "Cancel");
	UPROPERTY(EditAnywhere, Category = "Texts") FText ConfirmText = NSLOCTEXT("CustomColorPopup", "Preview", "Preview color");

	// --- Gradient look
	UPROPERTY(EditAnywhere, Category = "Gradient", meta = (ClampMin = "2")) int32 SVTextureSize = 64;
	UPROPERTY(EditAnywhere, Category = "Gradient", meta = (ClampMin = "2")) int32 HueTextureWidth = 256;
	UPROPERTY(EditAnywhere, Category = "Gradient") float SquareCornerRadius = 6.f;
	UPROPERTY(EditAnywhere, Category = "Gradient") float HueBarCornerRadius = 4.f;
	UPROPERTY(EditAnywhere, Category = "Gradient") float HueBarThickness = 26.f;
};
