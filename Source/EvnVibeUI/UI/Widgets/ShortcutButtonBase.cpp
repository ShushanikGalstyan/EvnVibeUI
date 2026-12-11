#include "ShortcutButtonBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UShortcutButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	SetLabel(LabelText);
	if (IsValid(ImageIcon) && IsValid(IconBrush.GetResourceObject())) { ImageIcon->SetBrush(IconBrush); }
	if (IsValid(ImageBorder)) { ImageBorder->SetVisibility(bShowBorder ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden); }
}

void UShortcutButtonBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetInputAction(InputAction);
}

void UShortcutButtonBase::SetLabel(const FText& InText)
{
	LabelText = InText;
	if (!IsValid(TextLabel)) { return; }
	TextLabel->SetText(InText);
	TextLabel->SetVisibility(InText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

void UShortcutButtonBase::SetInputAction(const FDataTableRowHandle& InAction)
{
	InputAction = InAction;
	if (!InputAction.IsNull()) { SetTriggeringInputAction(InputAction); }
}
