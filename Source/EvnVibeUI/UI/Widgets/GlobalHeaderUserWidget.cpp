#include "GlobalHeaderUserWidget.h"
#include "UI/Widgets/StatUserWidget.h"
#include "Components/TextBlock.h"

void UGlobalHeaderUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (IsValid(TextTitle) && !Title.IsEmpty()) TextTitle->SetText(Title);
}

void UGlobalHeaderUserWidget::SetVM(UGarageVM* InVM)
{
	if (IsValid(MoneyStatUserWidget))      MoneyStatUserWidget->SetVM(InVM);
	if (IsValid(ReputationStatUserWidget)) ReputationStatUserWidget->SetVM(InVM);
	if (IsValid(FollowersStatUserWidget))  FollowersStatUserWidget->SetVM(InVM);
}

void UGlobalHeaderUserWidget::SetTitle(const FText& InTitle)
{
	Title = InTitle;
	if (IsValid(TextTitle)) TextTitle->SetText(Title);
}
