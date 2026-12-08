#include "DialogButtonBase.h"
#include "UI/Widgets/KeyHintUserWidget.h"
#include "Components/TextBlock.h"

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
	if (IsValid(TextKey) && !InputAction.IsNull())
	{
		TextKey->SetText(UKeyHintUserWidget::GetKeyboardKeyText(InputAction));
	}
}

void UDialogButtonBase::ApplyInputAction()
{
	if (InputAction.IsNull()) return;
	SetTriggeringInputAction(InputAction);
	if (IsValid(TextKey))
	{
		TextKey->SetText(UKeyHintUserWidget::GetKeyboardKeyText(InputAction));
	}
}
