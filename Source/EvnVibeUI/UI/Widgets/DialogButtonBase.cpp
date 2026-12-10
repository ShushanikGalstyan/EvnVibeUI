#include "DialogButtonBase.h"
#include "Components/TextBlock.h"
#include "CommonUITypes.h"
#include "CommonInputTypeEnum.h"

FText UDialogButtonBase::GetInputActionKeyText() const
{
	const FCommonInputActionDataBase* Row = InputAction.GetRow<FCommonInputActionDataBase>(TEXT("DialogButtonBase"));
	if (!Row) return FText::GetEmpty();
	const FKey Key = Row->GetInputTypeInfo(ECommonInputType::MouseAndKeyboard, NAME_None).GetKey();
	if (!Key.IsValid()) return FText::GetEmpty();
	const FString Name = Key == EKeys::Escape ? FString(TEXT("ESC")) : Key.GetDisplayName(false).ToString().ToUpper();
	return FText::FromString(FString::Printf(TEXT("[%s]"), *Name));
}

void UDialogButtonBase::UpdateTextKey()
{
	if (!IsValid(TextKey)) return;
	if (!InputAction.IsNull()) TextKey->SetText(GetInputActionKeyText());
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
	if (!LabelText.IsEmpty()) SetLabel(LabelText);
	SetIconVisible(bIconVisible);
	UpdateTextKey();
}

void UDialogButtonBase::ApplyInputAction()
{
	if (InputAction.IsNull()) return;
	SetTriggeringInputAction(InputAction); // pressing the key clicks the button
	UpdateTextKey();                       // the key itself is written into TextKey
}

void UDialogButtonBase::SetLabel(const FText& InText)
{
	LabelText = InText;
	if (IsValid(TextLabel)) TextLabel->SetText(InText);
}

void UDialogButtonBase::SetIconVisible(bool bInVisible)
{
	bIconVisible = bInVisible;
	if (IsValid(ImageIcon)) ImageIcon->SetVisibility(bIconVisible ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}
