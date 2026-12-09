#include "CarDamagedUserWidget.h"
#include "CarDamagedItemUserWidget.h"
#include "Components/VerticalBox.h"

void UCarDamagedUserWidget::ClearItems()
{
	if (IsValid(VerticalBoxItems)) VerticalBoxItems->ClearChildren();
	UpdateVisibility();
}

void UCarDamagedUserWidget::AddItem(const FText& InCarName, int32 InPercent)
{
	if (!IsValid(VerticalBoxItems)) return;
	if (!ItemClass)
	{
		ItemClass = LoadClass<UCarDamagedItemUserWidget>(nullptr, TEXT("/Game/UI/SwapCar/WBP_CarDamageItem.WBP_CarDamageItem_C"));
	}
	if (!ItemClass) return;

	if (UCarDamagedItemUserWidget* Item = CreateWidget<UCarDamagedItemUserWidget>(this, ItemClass))
	{
		Item->SetCar(InCarName, InPercent);
		VerticalBoxItems->AddChildToVerticalBox(Item);
	}
	UpdateVisibility();
}

int32 UCarDamagedUserWidget::GetItemCount() const
{
	return IsValid(VerticalBoxItems) ? VerticalBoxItems->GetChildrenCount() : 0;
}

void UCarDamagedUserWidget::UpdateVisibility()
{
	SetVisibility(GetItemCount() > 0 ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}
