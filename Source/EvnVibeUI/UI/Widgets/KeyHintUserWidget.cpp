#include "KeyHintUserWidget.h"
#include "Components/TextBlock.h"
#include "CommonUITypes.h"
#include "CommonInputTypeEnum.h"

FText UKeyHintUserWidget::GetKeyboardKeyText(const FDataTableRowHandle& InAction)
{
	const FCommonInputActionDataBase* Row = InAction.GetRow<FCommonInputActionDataBase>(TEXT("KeyHint"));
	if (!Row) { return FText::GetEmpty(); }
	const FCommonInputTypeInfo& Info = Row->GetInputTypeInfo(ECommonInputType::MouseAndKeyboard, NAME_None);
	const FKey Key = Info.GetKey();
	if (!Key.IsValid()) { return FText::GetEmpty(); }

	// Modifiers from Additional Keys go first: "[Ctrl+S]".
	FString Name;
	for (const FKey& Extra : Info.GetAllKeys())
	{
		if (Extra == Key || !Extra.IsModifierKey()) { continue; }
		if (Extra == EKeys::LeftControl || Extra == EKeys::RightControl)  { Name += TEXT("Ctrl+"); }
		else if (Extra == EKeys::LeftShift || Extra == EKeys::RightShift) { Name += TEXT("Shift+"); }
		else if (Extra == EKeys::LeftAlt || Extra == EKeys::RightAlt)     { Name += TEXT("Alt+"); }
	}
	Name += Key == EKeys::Escape ? FString(TEXT("ESC")) : Key.GetDisplayName(false).ToString().ToUpper();
	return FText::FromString(FString::Printf(TEXT("[%s]"), *Name));
}

void UKeyHintUserWidget::SetInputAction(const FDataTableRowHandle& InAction)
{
	InputAction = InAction;
	if (const FCommonInputActionDataBase* Row = InputAction.GetRow<FCommonInputActionDataBase>(TEXT("KeyHint")))
	{
		KeyText = GetKeyboardKeyText(InputAction);
		if (ActionText.IsEmpty()) { ActionText = Row->DisplayName; }
	}
	ApplyTexts();
}

void UKeyHintUserWidget::ApplyTexts()
{
	if (IsValid(TextKey) && !KeyText.IsEmpty())       { TextKey->SetText(KeyText); }
	if (IsValid(TextAction) && !ActionText.IsEmpty()) { TextAction->SetText(ActionText); }
}

void UKeyHintUserWidget::SetActionText(const FText& InText)
{
	ActionText = InText;
	if (IsValid(TextAction)) { TextAction->SetText(ActionText); }
}

void UKeyHintUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!InputAction.IsNull()) { SetInputAction(InputAction); }
	else { ApplyTexts(); }
}
