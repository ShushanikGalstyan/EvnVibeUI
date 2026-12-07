#pragma once

#include "CoreMinimal.h"

class UMVVMViewModelBase;

/** Subscribes Owner to every FieldNotify field of a VM. */
namespace EvnMVVM
{
	void BindAll(UMVVMViewModelBase* VM, UObject* Owner, TFunction<void()> OnChanged);
	void UnbindAll(UMVVMViewModelBase* VM, UObject* Owner);
}
