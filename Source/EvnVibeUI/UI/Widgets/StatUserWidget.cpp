#include "StatUserWidget.h"
#include "UI/Common/EvnFormat.h"
#include "UI/VMs/GarageVM.h"
#include "UI/Common/EvnMVVM.h"
#include "Components/TextBlock.h"

void UStatUserWidget::SetVM(UGarageVM* InVM)
{
	EvnMVVM::UnbindAll(VM, this);
	VM = InVM;
	EvnMVVM::BindAll(VM, this, [this] { Refresh(); });
}

void UStatUserWidget::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

void UStatUserWidget::Refresh()
{
	if (!IsValid(VM) || !IsValid(TextValue)) { return; }

	double Value = 0.0;
	int32 Decimals = 0;
	switch (Stat)
	{
	case EGarageStat::Money:      Value = VM->GetMoney(); break;
	case EGarageStat::Reputation: Value = VM->GetReputation(); Decimals = 2; break;
	case EGarageStat::Followers:  Value = VM->GetFollowers(); break;
	}
	TextValue->SetText(FText::FromString(EvnFormat::WithCommas(Value, Decimals)));
}
