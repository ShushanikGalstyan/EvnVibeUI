#include "CustomizeUserWidget.h"
#include "PaintPanelUserWidget.h"
#include "CustomColorPopupUserWidget.h"
#include "UI/SwapCar/TabButtonBase.h"
#include "UI/Widgets/GlobalHeaderUserWidget.h"
#include "UI/Widgets/CurrentBuildUserWidget.h"
#include "UI/Widgets/KeyHintUserWidget.h"
#include "UI/Common/UIDebug.h"
#include "Components/WidgetSwitcher.h"
#include "CommonUITypes.h"
#include "Input/CommonUIInputTypes.h"

#define LOCTEXT_NAMESPACE "Customize"

namespace
{
	bool CustomizeHasRow(const FDataTableRowHandle& H)
	{
		return !H.IsNull() && H.GetRow<FCommonInputActionDataBase>(TEXT("Customize")) != nullptr;
	}
}

void UCustomizeUserWidget::SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM)
{
	GarageVM   = InGarageVM;
	CarBuildVM = InCarBuildVM;
	if (IsValid(GlobalHeader)) { GlobalHeader->SetVM(GarageVM); }
	if (IsValid(CurrentBuild)) { CurrentBuild->SetVM(CarBuildVM); }
}

void UCustomizeUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
}

void UCustomizeUserWidget::ApplyLabels()
{
	if (IsValid(GlobalHeader)) { GlobalHeader->SetTitle(TitleText); }
	if (IsValid(PaintTab)) { PaintTab->SetLabel(PaintTabText); }
	if (IsValid(VinylsTab)) { VinylsTab->SetLabel(VinylsTabText); }
}

void UCustomizeUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true;
	BindInputActions();
	SetupKeyHints();
	BindChildEvents();
}

void UCustomizeUserWidget::BindInputActions()
{
	auto Bind = [this](const FDataTableRowHandle& Action, const FSimpleDelegate& Delegate)
	{
		if (CustomizeHasRow(Action)) { ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(Action, false, Delegate))); }
	};
	Bind(SelectAction,      FSimpleDelegate::CreateUObject(this, &ThisClass::HandleSelectAction));
	// ESC: explicit binding (bIsBackHandler alone needs CommonUI's default back action in project settings).
	Bind(BackAction,        FSimpleDelegate::CreateWeakLambda(this, [this]() { NativeOnHandleBackAction(); }));
	Bind(BrowseLeftAction,  FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowse, -1));
	Bind(BrowseRightAction, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowse, +1));
}

void UCustomizeUserWidget::SetupKeyHints()
{
	auto SetupHint = [](UKeyHintUserWidget* Hint, const FText& Text, const FDataTableRowHandle& Action)
	{
		if (!IsValid(Hint)) { return; }
		Hint->SetActionText(Text);
		if (CustomizeHasRow(Action)) { Hint->SetInputAction(Action); }
	};
	SetupHint(KeyHintSelect, SelectHintText, SelectAction);
	SetupHint(KeyHintBack,   BackHintText,             BackAction);
	if (IsValid(KeyHintBrowse)) { KeyHintBrowse->SetActionText(BrowseHintText); }
}

void UCustomizeUserWidget::BindChildEvents()
{
	if (IsValid(PaintTab))  { PaintTab->OnClicked().AddWeakLambda(this, [this]() { ShowTab(PaintTabIndex); }); }
	if (IsValid(VinylsTab)) { VinylsTab->OnClicked().AddWeakLambda(this, [this]() { ShowTab(VinylsTabIndex); }); }

	if (IsValid(PaintPanel)) { PaintPanel->OnCustomColorRequested.AddUObject(this, &ThisClass::OpenCustomColorPopup); }
	if (IsValid(CustomColorPopup))
	{
		CustomColorPopup->OnColorPicked.AddWeakLambda(this, [this](const FLinearColor& C)
		{
			if (IsValid(PaintPanel)) { PaintPanel->SetCustomColor(C); }
		});
		CustomColorPopup->OnClosed.AddWeakLambda(this, [this]()
		{
			UWidget* W = IsValid(PaintPanel) ? PaintPanel->GetSelectedSwatch() : nullptr;
			if (IsValid(W)) { W->SetFocus(); }
		});
	}
}

void UCustomizeUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	if (IsValid(CustomColorPopup)) { CustomColorPopup->SetVisibility(ESlateVisibility::Collapsed); }
	ShowTab(PaintTabIndex);
}

void UCustomizeUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool UCustomizeUserWidget::NativeOnHandleBackAction()
{
	if (!IsActivated()) { return false; }
	if (IsPopupOpen()) { CustomColorPopup->Cancel(); return true; }

	UIPrint(TEXT("Customize: back [ESC] -> Garage"), FColor::Orange);
	DeactivateWidget();
	OnClosed.Broadcast();
	return true;
}

UWidget* UCustomizeUserWidget::NativeGetDesiredFocusTarget() const
{
	return IsValid(PaintPanel) ? PaintPanel->GetSelectedSwatch() : nullptr;
}

void UCustomizeUserWidget::ShowTab(int32 InIndex)
{
	if (IsValid(WidgetSwitcherTabs)) { WidgetSwitcherTabs->SetActiveWidgetIndex(InIndex); }
	if (IsValid(PaintTab))  { PaintTab->SetTabActive(InIndex == PaintTabIndex); }
	if (IsValid(VinylsTab)) { VinylsTab->SetTabActive(InIndex == VinylsTabIndex); }
}

bool UCustomizeUserWidget::IsPopupOpen() const
{
	return IsValid(CustomColorPopup) && CustomColorPopup->IsActivated();
}

void UCustomizeUserWidget::OpenCustomColorPopup()
{
	if (!IsValid(CustomColorPopup) || IsPopupOpen()) { return; }
	if (IsValid(PaintPanel)) { CustomColorPopup->SetColor(PaintPanel->GetPreviewColor()); }
	CustomColorPopup->ActivateWidget();
	if (UWidget* W = CustomColorPopup->GetDesiredFocusTarget()) { W->SetFocus(); }
}

void UCustomizeUserWidget::HandleSelectAction()
{
	if (IsPopupOpen()) { CustomColorPopup->Confirm(); return; }
	const bool bPaintTab = !IsValid(WidgetSwitcherTabs) || WidgetSwitcherTabs->GetActiveWidgetIndex() == PaintTabIndex;
	if (bPaintTab && IsValid(PaintPanel)) { PaintPanel->ConfirmSelected(); }
}

void UCustomizeUserWidget::HandleBrowse(int32 Dir)
{
	if (!IsPopupOpen() && IsValid(PaintPanel)) { PaintPanel->Browse(Dir); }
}

#undef LOCTEXT_NAMESPACE
