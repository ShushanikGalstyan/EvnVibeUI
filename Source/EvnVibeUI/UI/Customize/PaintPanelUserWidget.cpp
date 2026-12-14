#include "PaintPanelUserWidget.h"
#include "FinishButtonBase.h"
#include "ColorSwatchButtonBase.h"
#include "PaintColor.h"
#include "UI/Widgets/DialogButtonBase.h"
#include "Components/TextBlock.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"

#define LOCTEXT_NAMESPACE "PaintPanel"

namespace
{
	FPaintColor PaintPanelMakeColor(const FText& InName, uint32 InHex, bool bInCustom = false)
	{
		FPaintColor C;
		C.Name = InName;
		C.Color = FLinearColor(FColor((InHex >> 16) & 0xFF, (InHex >> 8) & 0xFF, InHex & 0xFF));
		C.bIsCustom = bInCustom;
		return C;
	}
}

UPaintPanelUserWidget::UPaintPanelUserWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Defaults only: editable in Class Defaults -> Paint -> Colors.
	Colors = {
		PaintPanelMakeColor(LOCTEXT("ColorArctic", "Arctic"),   0xFCFCFC),
		PaintPanelMakeColor(LOCTEXT("ColorSilver", "Silver"),   0xA8A9AC),
		PaintPanelMakeColor(LOCTEXT("ColorGraphite", "Graphite"), 0x4F5053),
		PaintPanelMakeColor(LOCTEXT("ColorObsidian", "Obsidian"), 0x18191C),
		PaintPanelMakeColor(LOCTEXT("ColorRuby", "Ruby"),     0xA21D32),
		PaintPanelMakeColor(LOCTEXT("ColorCopper", "Copper"),   0xE9942F),
		PaintPanelMakeColor(LOCTEXT("ColorSunburst", "Sunburst"), 0xF5D637),
		PaintPanelMakeColor(LOCTEXT("ColorSage", "Sage"),     0x719978),
		PaintPanelMakeColor(LOCTEXT("ColorCobalt", "Cobalt"),   0x266BB9),
		PaintPanelMakeColor(LOCTEXT("ColorViolet", "Violet"),   0x8551AC),
		PaintPanelMakeColor(LOCTEXT("ColorCustom", "Custom"),   0xFFFFFF, true),
	};
}

void UPaintPanelUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	EquippedColorIndex = FMath::Clamp(EquippedColorIndex, 0, FMath::Max(0, Colors.Num() - 1));
	PreviewColorIndex = EquippedColorIndex;
	PreviewFinish = EquippedFinish;
	BuildSwatches();
	Refresh();
}

void UPaintPanelUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	for (UFinishButtonBase* B : GetFinishButtons())
	{
		B->OnClicked().AddWeakLambda(this, [this, B]()
		{
			if (IsValid(B))
			{
				SelectFinish(B->GetFinish());
			}
		});
	}
	if (IsValid(ResetButtonBase)) { ResetButtonBase->OnClicked().AddUObject(this, &ThisClass::ResetToEquipped); }
	if (IsValid(EquipButtonBase)) { EquipButtonBase->OnClicked().AddUObject(this, &ThisClass::EquipPreview); }
}

TArray<UFinishButtonBase*> UPaintPanelUserWidget::GetFinishButtons() const
{
	TArray<UFinishButtonBase*> Out;
	for (UFinishButtonBase* B : { FinishSolid.Get(), FinishMetallic.Get(), FinishMatte.Get(), FinishPearl.Get() })
	{
		if (IsValid(B)) { Out.Add(B); }
	}
	return Out;
}

void UPaintPanelUserWidget::BuildSwatches()
{
	if (!IsValid(HorizontalBoxColors)) { return; }
	HorizontalBoxColors->ClearChildren();
	Swatches.Reset();

	if (!IsValid(SwatchClass.Get())) { return; }

	for (int32 i = 0; i < Colors.Num(); ++i)
	{
		UColorSwatchButtonBase* S = CreateWidget<UColorSwatchButtonBase>(this, SwatchClass);
		if (!IsValid(S)) { continue; }
		S->SetPaintColor(Colors[i], i);
		if (UHorizontalBoxSlot* HSlot = HorizontalBoxColors->AddChildToHorizontalBox(S))
		{
			HSlot->SetPadding(FMargin(i == 0 ? 0.f : SwatchPadding, 0.f, SwatchPadding, 0.f));
		}
		if (!IsDesignTime())
		{
			S->OnClicked().AddWeakLambda(this, [this, i]()
			{
				// 1st click previews the color; 2nd click (or any click on Custom) = E.
				const bool bWasSelected = (PreviewColorIndex == i);
				SelectColor(i);
				if (bWasSelected || Colors[i].bIsCustom) { ConfirmSelected(); }
			});
		}
		Swatches.Add(S);
	}
}

void UPaintPanelUserWidget::Browse(int32 Direction)
{
	if (Colors.Num() == 0) { return; }
	SelectColor(FMath::Clamp(PreviewColorIndex + Direction, 0, Colors.Num() - 1));
	if (UWidget* W = GetSelectedSwatch()) { W->SetFocus(); }
}

void UPaintPanelUserWidget::SelectColor(int32 InIndex)
{
	if (!Colors.IsValidIndex(InIndex)) { return; }
	PreviewColorIndex = InIndex;
	RefreshAndPreview();
}

void UPaintPanelUserWidget::SelectFinish(EPaintFinish InFinish)
{
	PreviewFinish = InFinish;
	RefreshAndPreview();
}

void UPaintPanelUserWidget::ConfirmSelected()
{
	if (!Colors.IsValidIndex(PreviewColorIndex)) { return; }
	if (Colors[PreviewColorIndex].bIsCustom) { OnCustomColorRequested.Broadcast(); }
	else { EquipPreview(); }
}

void UPaintPanelUserWidget::SetCustomColor(const FLinearColor& InColor)
{
	PreviewCustomColor = InColor;
	RefreshAndPreview();
}

void UPaintPanelUserWidget::EquipPreview()
{
	EquippedColorIndex = PreviewColorIndex;
	EquippedFinish = PreviewFinish;
	EquippedCustomColor = PreviewCustomColor;
	Refresh();
	OnPaintEquipped.Broadcast(GetPreviewColor(), PreviewFinish);
}

void UPaintPanelUserWidget::ResetToEquipped()
{
	PreviewColorIndex = EquippedColorIndex;
	PreviewFinish = EquippedFinish;
	PreviewCustomColor = EquippedCustomColor;
	RefreshAndPreview();
}

void UPaintPanelUserWidget::RefreshAndPreview()
{
	Refresh();
	OnPaintPreview.Broadcast(GetPreviewColor(), PreviewFinish);
}

FLinearColor UPaintPanelUserWidget::GetPreviewColor() const
{
	if (!Colors.IsValidIndex(PreviewColorIndex)) { return FLinearColor::White; }
	return Colors[PreviewColorIndex].bIsCustom ? PreviewCustomColor : Colors[PreviewColorIndex].Color;
}

UWidget* UPaintPanelUserWidget::GetSelectedSwatch() const
{
	return Swatches.IsValidIndex(PreviewColorIndex) ? Swatches[PreviewColorIndex].Get() : nullptr;
}

FText UPaintPanelUserWidget::GetPaintName(int32 InColorIndex, EPaintFinish InFinish) const
{
	const FText ColorName = Colors.IsValidIndex(InColorIndex) ? Colors[InColorIndex].Name : FText::GetEmpty();
	return FText::Format(PaintNameFormat, ColorName, PaintFinish::GetDisplayName(InFinish));
}

void UPaintPanelUserWidget::Refresh()
{
	for (UFinishButtonBase* B : GetFinishButtons())
	{
		if (IsValid(B))
		{
			B->SetFinishSelected(B->GetFinish() == PreviewFinish);
		}
	}
	for (int32 i = 0; i < Swatches.Num(); ++i)
	{
		if (IsValid(Swatches[i])) { Swatches[i]->SetSwatchSelected(i == PreviewColorIndex); }
	}

	if (IsValid(TextPaintName)) { TextPaintName->SetText(GetPaintName(PreviewColorIndex, PreviewFinish)); }
	if (IsValid(TextCurrentFinish))
	{
		TextCurrentFinish->SetText(FText::Format(CurrentFinishFormat, GetPaintName(EquippedColorIndex, EquippedFinish)));
	}

	const bool bCustom = Colors.IsValidIndex(PreviewColorIndex) && Colors[PreviewColorIndex].bIsCustom;
	const bool bIsEquipped = PreviewColorIndex == EquippedColorIndex && PreviewFinish == EquippedFinish
		&& (!bCustom || PreviewCustomColor.Equals(EquippedCustomColor));
	if (IsValid(EquipButtonBase))
	{
		EquipButtonBase->SetLabel(bIsEquipped ? EquippedText : EquipText);
		EquipButtonBase->SetIconVisible(bIsEquipped); // check mark
		EquipButtonBase->SetIsEnabled(!bIsEquipped);
	}
	if (IsValid(ResetButtonBase))
	{
		ResetButtonBase->SetLabel(ResetText);
		ResetButtonBase->SetIsEnabled(!bIsEquipped);
	}
}

#undef LOCTEXT_NAMESPACE
