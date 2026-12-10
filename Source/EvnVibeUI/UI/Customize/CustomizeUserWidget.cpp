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
	const TCHAR* CustomizeInputTablePath = TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions");

	bool CustomizeHasRow(const FDataTableRowHandle& H)
	{
		return !H.IsNull() && H.GetRow<FCommonInputActionDataBase>(TEXT("Customize")) != nullptr;
	}
}

void UCustomizeUserWidget::SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM)
{
	GarageVM   = InGarageVM;
	CarBuildVM = InCarBuildVM;
	if (IsValid(GlobalHeader)) GlobalHeader->SetVM(GarageVM);
	if (IsValid(CurrentBuild)) CurrentBuild->SetVM(CarBuildVM);
}

void UCustomizeUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	bIsBackHandler = true;

	UDataTable* Table = LoadObject<UDataTable>(nullptr, CustomizeInputTablePath);
	auto Fill = [Table](FDataTableRowHandle& H, const TCHAR* Row)
	{
		if (!H.DataTable) H.DataTable = Table;
		if (H.RowName.IsNone()) H.RowName = Row;
	};
	Fill(SelectAction, TEXT("Select"));
	Fill(BackAction, TEXT("Back"));
	Fill(BrowseLeftAction, TEXT("BrowseLeft"));
	Fill(BrowseRightAction, TEXT("BrowseRight"));

	if (CustomizeHasRow(SelectAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(SelectAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleSelectAction))));
	if (CustomizeHasRow(BackAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BackAction, false, FSimpleDelegate::CreateWeakLambda(this, [this]() { NativeOnHandleBackAction(); }))));
	if (CustomizeHasRow(BrowseLeftAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BrowseLeftAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowseLeftAction))));
	if (CustomizeHasRow(BrowseRightAction))
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BrowseRightAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBrowseRightAction))));

	// Key hints
	if (IsValid(KeyHintSelect)) { KeyHintSelect->SetActionText(LOCTEXT("KeySelect", "Choose a color")); if (CustomizeHasRow(SelectAction)) KeyHintSelect->SetInputAction(SelectAction); }
	if (IsValid(KeyHintBack))   { KeyHintBack->SetActionText(LOCTEXT("KeyBack", "Back"));               if (CustomizeHasRow(BackAction))   KeyHintBack->SetInputAction(BackAction); }
	if (IsValid(KeyHintBrowse)) KeyHintBrowse->SetActionText(LOCTEXT("KeyBrowse", "Browse colors"));

	if (IsValid(GlobalHeader)) GlobalHeader->SetTitle(LOCTEXT("Title", "CUSTOMIZE"));

	if (IsValid(PaintTab))  PaintTab->OnClicked().AddWeakLambda(this, [this]() { ShowTab(PaintTabIndex); });
	if (IsValid(VinylsTab)) VinylsTab->OnClicked().AddWeakLambda(this, [this]() { ShowTab(VinylsTabIndex); });

	if (IsValid(PaintPanel)) PaintPanel->OnCustomColorRequested.AddUObject(this, &ThisClass::OpenCustomColorPopup);
	if (IsValid(CustomColorPopup))
	{
		CustomColorPopup->OnColorPicked.AddWeakLambda(this, [this](const FLinearColor& C)
		{
			if (IsValid(PaintPanel)) PaintPanel->SetCustomColor(C);
		});
		CustomColorPopup->OnClosed.AddWeakLambda(this, [this]()
		{
			if (IsValid(PaintPanel)) if (UWidget* W = PaintPanel->GetSelectedSwatch()) W->SetFocus();
		});
	}
}

void UCustomizeUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	if (IsValid(CustomColorPopup)) CustomColorPopup->SetVisibility(ESlateVisibility::Collapsed);
	ShowTab(PaintTabIndex);
}

void UCustomizeUserWidget::NativeOnDeactivated()
{
	SetVisibility(ESlateVisibility::Collapsed);
	Super::NativeOnDeactivated();
}

bool UCustomizeUserWidget::NativeOnHandleBackAction()
{
	if (!IsActivated()) return false;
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
	if (IsValid(WidgetSwitcherTabs)) WidgetSwitcherTabs->SetActiveWidgetIndex(InIndex);
	if (IsValid(PaintTab))  PaintTab->SetTabActive(InIndex == PaintTabIndex);
	if (IsValid(VinylsTab)) VinylsTab->SetTabActive(InIndex == VinylsTabIndex);
}

bool UCustomizeUserWidget::IsPopupOpen() const
{
	return IsValid(CustomColorPopup) && CustomColorPopup->IsActivated();
}

void UCustomizeUserWidget::OpenCustomColorPopup()
{
	if (!IsValid(CustomColorPopup) || IsPopupOpen()) return;
	if (IsValid(PaintPanel)) CustomColorPopup->SetColor(PaintPanel->GetPreviewColor());
	CustomColorPopup->ActivateWidget();
	if (UWidget* W = CustomColorPopup->GetDesiredFocusTarget()) W->SetFocus();
}

void UCustomizeUserWidget::HandleSelectAction()
{
	if (IsPopupOpen()) { CustomColorPopup->Confirm(); return; }
	const bool bPaintTab = !IsValid(WidgetSwitcherTabs) || WidgetSwitcherTabs->GetActiveWidgetIndex() == PaintTabIndex;
	if (bPaintTab && IsValid(PaintPanel)) PaintPanel->ConfirmSelected();
}

void UCustomizeUserWidget::HandleBrowseLeftAction()
{
	if (!IsPopupOpen() && IsValid(PaintPanel)) PaintPanel->Browse(-1);
}

void UCustomizeUserWidget::HandleBrowseRightAction()
{
	if (!IsPopupOpen() && IsValid(PaintPanel)) PaintPanel->Browse(1);
}

#undef LOCTEXT_NAMESPACE
