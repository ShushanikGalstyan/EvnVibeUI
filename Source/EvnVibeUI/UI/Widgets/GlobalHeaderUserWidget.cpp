#include "GlobalHeaderUserWidget.h"
#include "UI/Widgets/StatUserWidget.h"
#include "Components/TextBlock.h"

void UGlobalHeaderUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
	if (!Title.IsEmpty()) { SetTitle(Title); }
}

void UGlobalHeaderUserWidget::ApplyLabels()
{
	if (IsValid(MoneyStatUserWidget)) { MoneyStatUserWidget->SetTitle(MoneyText); }
	if (IsValid(ReputationStatUserWidget)) { ReputationStatUserWidget->SetTitle(ReputationText); }
	if (IsValid(FollowersStatUserWidget)) { FollowersStatUserWidget->SetTitle(FollowersText); }
}

void UGlobalHeaderUserWidget::SetVM(UGarageVM* InVM)
{
	if (IsValid(MoneyStatUserWidget))      { MoneyStatUserWidget->SetVM(InVM); }
	if (IsValid(ReputationStatUserWidget)) { ReputationStatUserWidget->SetVM(InVM); }
	if (IsValid(FollowersStatUserWidget))  { FollowersStatUserWidget->SetVM(InVM); }
}

void UGlobalHeaderUserWidget::SetTitle(const FText& InTitle)
{
	Title = InTitle;
	if (IsValid(TextTitle)) { TextTitle->SetText(Title); }
}
