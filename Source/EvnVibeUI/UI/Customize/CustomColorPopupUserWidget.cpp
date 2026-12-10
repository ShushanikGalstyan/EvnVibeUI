#include "CustomColorPopupUserWidget.h"
#include "UI/Widgets/DialogButtonBase.h"
#include "UI/Common/UIDebug.h"
#include "Components/Image.h"
#include "Components/Slider.h"
#include "Components/OverlaySlot.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/PanelWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Engine/DataTable.h"
#include "Engine/Texture2D.h"
#include "TextureResource.h"

#define LOCTEXT_NAMESPACE "CustomColorPopup"

namespace
{
	/** This popup's buttons are narrow: center "label [key]" instead of the wide side paddings of the shared WBPs. */
	void CustomColorCenterContent(const UUserWidget* Button)
	{
		UWidget* Key = IsValid(Button) && Button->WidgetTree ? Button->WidgetTree->FindWidget(TEXT("TextKey")) : nullptr;
		if (!Key) return;
		if (UHorizontalBoxSlot* KeySlot = Cast<UHorizontalBoxSlot>(Key->Slot)) KeySlot->SetPadding(FMargin(10.f, 0.f, 0.f, 0.f));
		UPanelWidget* Content = Key->GetParent();
		if (UOverlaySlot* ContentSlot = Content ? Cast<UOverlaySlot>(Content->Slot) : nullptr)
		{
			ContentSlot->SetPadding(FMargin(0.f));
			ContentSlot->SetHorizontalAlignment(HAlign_Center);
		}
	}

	UTexture2D* CustomColorMakeTexture(int32 W, int32 H)
	{
		UTexture2D* T = UTexture2D::CreateTransient(W, H, PF_B8G8R8A8);
		if (!T) return nullptr;
		T->Filter = TF_Bilinear;
		T->AddressX = TA_Clamp;
		T->AddressY = TA_Clamp;
		T->SRGB = true;
		T->UpdateResource();
		return T;
	}

	void CustomColorUpload(UTexture2D* T, const TArray<FColor>& Pixels, int32 W, int32 H)
	{
		if (!T) return;
		// Pixels must stay alive until the render thread copies them (they are members of the popup).
		FUpdateTextureRegion2D* Region = new FUpdateTextureRegion2D(0, 0, 0, 0, W, H);
		T->UpdateTextureRegions(0, 1, Region, W * sizeof(FColor), sizeof(FColor), (uint8*)Pixels.GetData(),
			[](uint8*, const FUpdateTextureRegion2D* R) { delete R; });
	}

	FSlateBrush CustomColorRoundedBrush(UTexture2D* T, float Radius)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(T);
		Brush.DrawAs = ESlateBrushDrawType::RoundedBox;
		Brush.OutlineSettings.CornerRadii = FVector4(Radius, Radius, Radius, Radius);
		Brush.OutlineSettings.RoundingType = ESlateBrushRoundingType::FixedRadius;
		Brush.OutlineSettings.Width = 0.f;
		return Brush;
	}
}

void UCustomColorPopupUserWidget::SetColor(const FLinearColor& InColor)
{
	const FColor SRGB = InColor.ToFColor(true);
	const FLinearColor HSV = FLinearColor(SRGB.R / 255.f, SRGB.G / 255.f, SRGB.B / 255.f).LinearRGBToHSV(); // R = hue degrees, G = S, B = V
	Hue = HSV.R / 360.f;
	Saturation = HSV.G;
	Value = HSV.B;
	if (IsValid(SliderHue)) SliderHue->SetValue(Hue);
	Refresh();
}

FLinearColor UCustomColorPopupUserWidget::GetColor() const
{
	// HSV is in sRGB space (like the gradients) -> convert to linear for UMG / materials.
	return FLinearColor::FromSRGBColor(FLinearColor(Hue * 360.f, Saturation, Value).HSVToLinearRGB().ToFColor(false));
}

void UCustomColorPopupUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	CustomColorCenterContent(CancelButtonBase);
	CustomColorCenterContent(ConfirmButtonBase);
	if (IsValid(SliderHue)) SliderHue->SetValue(Hue);
	Refresh();
}

void UCustomColorPopupUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true;

	UDataTable* Table = LoadObject<UDataTable>(nullptr, TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions"));
	if (IsValid(CancelButtonBase))
	{
		FDataTableRowHandle Back; Back.DataTable = Table; Back.RowName = TEXT("Back");
		CancelButtonBase->SetInputAction(Back);
		CancelButtonBase->OnClicked().AddUObject(this, &ThisClass::Cancel);
	}
	if (IsValid(ConfirmButtonBase))
	{
		FDataTableRowHandle Select; Select.DataTable = Table; Select.RowName = TEXT("Select");
		ConfirmButtonBase->SetInputAction(Select);
		ConfirmButtonBase->OnClicked().AddUObject(this, &ThisClass::Confirm);
	}
	if (IsValid(SliderHue)) SliderHue->OnValueChanged.AddDynamic(this, &ThisClass::HandleHueChanged);

	if (IsValid(CancelButtonBase))  CancelButtonBase->SetLabel(LOCTEXT("Cancel", "Cancel"));
	if (IsValid(ConfirmButtonBase)) ConfirmButtonBase->SetLabel(LOCTEXT("Preview", "Preview color"));
}

void UCustomColorPopupUserWidget::CreateGradientTextures()
{
	if (!SVTexture && IsValid(ImageSaturationValue))
	{
		SVTexture = CustomColorMakeTexture(SVTextureSize, SVTextureSize);
		SVPixels.SetNumZeroed(SVTextureSize * SVTextureSize);
		ImageSaturationValue->SetBrush(CustomColorRoundedBrush(SVTexture, 6.f));
		ImageSaturationValue->SetColorAndOpacity(FLinearColor::White);
		BuiltHue = -1.f;
	}

	if (!HueTexture && IsValid(SliderHue))
	{
		HueTexture = CustomColorMakeTexture(HueTextureWidth, 1);
		TArray<FColor> HuePixels;
		HuePixels.SetNum(HueTextureWidth);
		for (int32 x = 0; x < HueTextureWidth; ++x)
		{
			HuePixels[x] = FLinearColor(360.f * x / (HueTextureWidth - 1), 1.f, 1.f).HSVToLinearRGB().ToFColor(false); // HSV values are sRGB
		}
		// One-time upload: copy into the mip directly so the local array can go away.
		if (FTexturePlatformData* PD = HueTexture->GetPlatformData())
		{
			void* Data = PD->Mips[0].BulkData.Lock(LOCK_READ_WRITE);
			FMemory::Memcpy(Data, HuePixels.GetData(), HuePixels.Num() * sizeof(FColor));
			PD->Mips[0].BulkData.Unlock();
			HueTexture->UpdateResource();
		}

		FSliderStyle Style = SliderHue->GetWidgetStyle();
		const FSlateBrush Bar = CustomColorRoundedBrush(HueTexture, 4.f);
		Style.SetNormalBarImage(Bar);
		Style.SetHoveredBarImage(Bar);
		Style.SetDisabledBarImage(Bar);
		Style.SetBarThickness(26.f);
		SliderHue->SetWidgetStyle(Style);
		SliderHue->SetSliderBarColor(FLinearColor::White);
	}
}

void UCustomColorPopupUserWidget::UpdateSVTexture()
{
	if (!SVTexture || FMath::IsNearlyEqual(BuiltHue, Hue)) return;
	BuiltHue = Hue;

	// Same HSV -> RGB as GetColor(), done in sRGB (display) space so the gradient looks even, not abrupt.
	const int32 N = SVTextureSize;
	for (int32 y = 0; y < N; ++y)
	{
		const float V = 1.f - float(y) / (N - 1);
		for (int32 x = 0; x < N; ++x)
		{
			const float S = float(x) / (N - 1);
			SVPixels[y * N + x] = FLinearColor(Hue * 360.f, S, V).HSVToLinearRGB().ToFColor(false);
		}
	}
	CustomColorUpload(SVTexture, SVPixels, N, N);
}

void UCustomColorPopupUserWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// The marker needs the square's real size, known only after layout.
	if (IsValid(ImageSaturationValue) && ImageSaturationValue->GetCachedGeometry().GetLocalSize() != LastSVSize)
	{
		UpdateMarker();
	}
}

void UCustomColorPopupUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::Visible); // Visible: receives mouse for the SV square
}

void UCustomColorPopupUserWidget::NativeOnDeactivated()
{
	bDraggingSV = false;
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool UCustomColorPopupUserWidget::NativeOnHandleBackAction()
{
	Cancel();
	return true;
}

UWidget* UCustomColorPopupUserWidget::NativeGetDesiredFocusTarget() const
{
	return ConfirmButtonBase;
}

void UCustomColorPopupUserWidget::Confirm()
{
	if (!IsActivated()) return;
	UIPrint(TEXT("Custom color: preview"), FColor::Green);
	const FLinearColor Picked = GetColor();
	DeactivateWidget();
	OnColorPicked.Broadcast(Picked);
	OnClosed.Broadcast();
}

void UCustomColorPopupUserWidget::Cancel()
{
	if (!IsActivated()) return;
	UIPrint(TEXT("Custom color: cancel"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
}

FReply UCustomColorPopupUserWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton && PickSaturationValue(InMouseEvent.GetScreenSpacePosition()))
	{
		bDraggingSV = true;
		return FReply::Handled().CaptureMouse(TakeWidget());
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UCustomColorPopupUserWidget::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bDraggingSV)
	{
		PickSaturationValue(InMouseEvent.GetScreenSpacePosition());
		return FReply::Handled();
	}
	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

FReply UCustomColorPopupUserWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bDraggingSV && InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bDraggingSV = false;
		return FReply::Handled().ReleaseMouseCapture();
	}
	return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}

bool UCustomColorPopupUserWidget::PickSaturationValue(const FVector2D& InScreenPos)
{
	if (!IsValid(ImageSaturationValue)) return false;
	const FGeometry& Geo = ImageSaturationValue->GetCachedGeometry();
	const FVector2D Size = Geo.GetLocalSize();
	if (Size.X <= 0.f || Size.Y <= 0.f) return false;

	const FVector2D Local = Geo.AbsoluteToLocal(InScreenPos);
	if (!bDraggingSV && (Local.X < 0.f || Local.Y < 0.f || Local.X > Size.X || Local.Y > Size.Y)) return false;

	Saturation = FMath::Clamp(Local.X / Size.X, 0.f, 1.f);
	Value      = 1.f - FMath::Clamp(Local.Y / Size.Y, 0.f, 1.f);
	Refresh();
	return true;
}

void UCustomColorPopupUserWidget::HandleHueChanged(float InValue)
{
	Hue = FMath::Clamp(InValue, 0.f, 1.f);
	Refresh();
}

void UCustomColorPopupUserWidget::Refresh()
{
	CreateGradientTextures();
	UpdateSVTexture();
	if (IsValid(ImageSelectedColor)) ImageSelectedColor->SetColorAndOpacity(GetColor());
	UpdateMarker();
}

void UCustomColorPopupUserWidget::UpdateMarker()
{
	if (!IsValid(ImageSVMarker) || !IsValid(ImageSaturationValue)) return;
	LastSVSize = ImageSaturationValue->GetCachedGeometry().GetLocalSize();
	const FVector2D Marker = ImageSVMarker->GetDesiredSize();
	ImageSVMarker->SetRenderTranslation(FVector2D(Saturation * LastSVSize.X, (1.f - Value) * LastSVSize.Y) - Marker * 0.5f);
}

#undef LOCTEXT_NAMESPACE
