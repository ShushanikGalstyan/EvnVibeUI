#include "EvnMVVM.h"
#include "MVVMViewModelBase.h"

void EvnMVVM::BindAll(UMVVMViewModelBase* VM, UObject* Owner, TFunction<void()> OnChanged)
{
	if (!VM || !Owner) return;
	const auto& Descriptor = VM->GetFieldNotificationDescriptor();
	Descriptor.ForEachField(VM->GetClass(), [VM, Owner, OnChanged](UE::FieldNotification::FFieldId FieldId)
	{
		VM->AddFieldValueChangedDelegate(FieldId,
			INotifyFieldValueChanged::FFieldValueChangedDelegate::CreateWeakLambda(Owner,
				[OnChanged](UObject*, UE::FieldNotification::FFieldId) { OnChanged(); }));
		return true;
	});
	OnChanged();
}

void EvnMVVM::UnbindAll(UMVVMViewModelBase* VM, UObject* Owner)
{
	if (VM && Owner) VM->RemoveAllFieldValueChangedDelegates(Owner);
}
