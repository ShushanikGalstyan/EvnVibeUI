#include "TabButtonBase.h"

UTabButtonBase::UTabButtonBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsSelectable(true);
	SetIsToggleable(false); // clicking the active tab keeps it active
}

void UTabButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	UpdateVisuals();
}

void UTabButtonBase::SetTabActive(bool bInActive)
{
	bTabActive = bInActive;
	UpdateVisuals();
}

void UTabButtonBase::UpdateVisuals()
{
	if (GetSelected() != bTabActive)
	{
		SetSelectedInternal(bTabActive, false, false); // no sound / no broadcast
	}
}
