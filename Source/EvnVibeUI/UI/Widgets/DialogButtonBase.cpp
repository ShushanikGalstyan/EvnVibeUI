#include "DialogButtonBase.h"
#include "UI/Widgets/KeyHintUserWidget.h"
#include "Components/TextBlock.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/OverlaySlot.h"
#include "CommonUITypes.h"
#include "CommonInputTypeEnum.h"
#include "Framework/Application/SlateApplication.h"

FText UDialogButtonBase::GetInputActionKeyText() const
{
	return UKeyHintUserWidget::GetKeyboardKeyText(InputAction);
}

void UDialogButtonBase::UpdateTextKey()
{
	if (!IsValid(TextKey)) { return; }
	if (!InputAction.IsNull()) { TextKey->SetText(GetInputActionKeyText()); }
	// No key -> no gap after the label.
	TextKey->SetVisibility(TextKey->GetText().IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

void UDialogButtonBase::SetInputAction(const FDataTableRowHandle& InAction)
{
	InputAction = InAction;
	ApplyInputAction();
}

void UDialogButtonBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	ApplyInputAction();
}

void UDialogButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!LabelText.IsEmpty()) { SetLabel(LabelText); }
	SetIconVisible(bIconVisible);
	UpdateTextKey();
}

void UDialogButtonBase::ApplyInputAction()
{
	if (InputAction.IsNull()) { return; }
	SetTriggeringInputAction(InputAction); // pressing the key clicks the button
	UpdateTextKey();                       // the key itself is written into TextKey
}

void UDialogButtonBase::SetLabel(const FText& InText)
{
	LabelText = InText;
	if (IsValid(TextLabel)) { TextLabel->SetText(InText); }
}

void UDialogButtonBase::SetIconVisible(bool bInVisible)
{
	bIconVisible = bInVisible;
	if (IsValid(ImageIcon)) { ImageIcon->SetVisibility(bIconVisible ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed); }
}

void UDialogButtonBase::CenterContent()
{
	if (IsValid(TextKey))
	{
		UHorizontalBoxSlot* KeySlot = Cast<UHorizontalBoxSlot>(TextKey->Slot);
		if (IsValid(KeySlot)) { KeySlot->SetPadding(CenteredKeyPadding); }
	}
	if (IsValid(HorizontalBoxContent))
	{
		UOverlaySlot* ContentSlot = Cast<UOverlaySlot>(HorizontalBoxContent->Slot);
		if (!IsValid(ContentSlot)) { return; }
		ContentSlot->SetPadding(CenteredContentPadding);
		ContentSlot->SetHorizontalAlignment(HAlign_Center);
	}
}

void UDialogButtonBase::NativeConstruct()
{
	Super::NativeConstruct();
	if (PreInputKeyHandle.IsValid() || !FSlateApplication::IsInitialized()) { return; }
	PreInputKeyHandle = FSlateApplication::Get().OnApplicationPreInputKeyDownListener().AddUObject(this, &ThisClass::HandlePreInputKeyDown);
}

void UDialogButtonBase::NativeDestruct()
{
	if (FSlateApplication::IsInitialized()) { FSlateApplication::Get().OnApplicationPreInputKeyDownListener().Remove(PreInputKeyHandle); }
	PreInputKeyHandle.Reset();
	Super::NativeDestruct();
}

void UDialogButtonBase::HandlePreInputKeyDown(const FKeyEvent& KeyEvent)
{
	LastKeyEvent = KeyEvent;
}

bool UDialogButtonBase::IsComboIncomplete() const
{
	const FKey Last = LastKeyEvent.GetKey();
	const FCommonInputActionDataBase* Row = InputAction.GetRow<FCommonInputActionDataBase>(TEXT("DialogButtonBase"));
	if (!Row || Last.IsGamepadKey()) { return false; }

	for (const FKey& Key : Row->GetInputTypeInfo(ECommonInputType::MouseAndKeyboard, NAME_None).GetAllKeys())
	{
		if (!Key.IsModifierKey()) { continue; }
		if (Last.IsModifierKey()) { return true; } // only the modifier was pressed
		if ((Key == EKeys::LeftControl || Key == EKeys::RightControl) && !LastKeyEvent.IsControlDown()) { return true; }
		if ((Key == EKeys::LeftShift || Key == EKeys::RightShift) && !LastKeyEvent.IsShiftDown()) { return true; }
		if ((Key == EKeys::LeftAlt || Key == EKeys::RightAlt) && !LastKeyEvent.IsAltDown()) { return true; }
	}
	return false;
}

void UDialogButtonBase::HandleTriggeringActionCommited()
{
	if (!IsComboIncomplete()) { Super::HandleTriggeringActionCommited(); }
}

void UDialogButtonBase::HandleTriggeringActionCommited(bool& bPassthrough)
{
	if (!IsComboIncomplete()) { Super::HandleTriggeringActionCommited(bPassthrough); }
}
