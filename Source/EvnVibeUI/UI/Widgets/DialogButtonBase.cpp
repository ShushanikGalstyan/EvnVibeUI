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
	if (IsValid(TextKey) && !InputAction.IsNull())
	{
		TextKey->SetText(GetInputActionKeyText());
	}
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
	UpdateTextKey();
}

void UDialogButtonBase::ApplyInputAction()
{
	if (InputAction.IsNull()) return;
	SetTriggeringInputAction(InputAction); // pressing the key clicks the button
	UpdateTextKey();                       // the key itself is written into TextKey
}
