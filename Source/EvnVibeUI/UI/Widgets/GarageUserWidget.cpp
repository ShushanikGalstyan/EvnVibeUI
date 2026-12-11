#include "GarageUserWidget.h"
#include "UI/VMs/GarageVM.h"
#include "UI/VMs/ServiceVM.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Common/UIDebug.h"
#include "UI/Widgets/MenuButtonBase.h"
#include "UI/Widgets/ServiceButtonBase.h"
#include "UI/Widgets/StatUserWidget.h"
#include "UI/Widgets/LicensePlateUserWidget.h"
#include "UI/Widgets/EditPlateNumberUserWidget.h"
#include "UI/Widgets/PlateConfirmPopupUserWidget.h"
#include "UI/Widgets/KeyHintUserWidget.h"
#include "UI/Widgets/CurrentBuildUserWidget.h"
#include "UI/Widgets/RepairPopupUserWidget.h"
#include "UI/Widgets/KeepLastVehiclePopupUserWidget.h"
#include "UI/SwapCar/CarDataAsset.h"
#include "UI/Widgets/GlobalHeaderUserWidget.h"
#include "UI/Widgets/ShortcutButtonBase.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Components/SizeBox.h"
#include "Animation/WidgetAnimation.h"
#include "Input/CommonUIInputTypes.h"
#include "UI/Common/EvnFormat.h"

#define LOCTEXT_NAMESPACE "Garage"

/** "SWAP CAR" -> "Swap Car" (first letter of every word uppercase, rest lowercase). */
static FString ToTitleCase(const FString& In)
{
	FString Out = In.ToLower();
	bool bWordStart = true;
	for (TCHAR& C : Out)
	{
		if (FChar::IsWhitespace(C) || C == TEXT('/')) { bWordStart = true; continue; }
		if (bWordStart) { C = FChar::ToUpper(C); bWordStart = false; }
	}
	return Out;
}

void UGarageUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyLabels();
	if (IsValid(SizeBoxRepairIssue)) { SizeBoxRepairIssue->SetVisibility(ESlateVisibility::Collapsed); }
}

void UGarageUserWidget::ApplyLabels()
{
	if (IsValid(GlobalHeader)) { GlobalHeader->SetTitle(GarageTitleText); }
	if (IsValid(RideButtonBase)) { RideButtonBase->SetLabel(RideText); }
	if (IsValid(SwapCarButtonBase)) { SwapCarButtonBase->SetLabel(SwapCarText); }
	if (IsValid(CustomizeButtonBase)) { CustomizeButtonBase->SetLabel(CustomizeText); }
	if (IsValid(SellCarButtonBase)) { SellCarButtonBase->SetLabel(SellCarText); }
	if (IsValid(RepairButtonBase)) { RepairButtonBase->SetLabel(RepairText); }
	if (IsValid(RepairButtonBase)) { RepairButtonBase->SetSubLabel(RepairSubText); }
	if (IsValid(CarWashButtonBase)) { CarWashButtonBase->SetLabel(CarWashText); }
	if (IsValid(CarWashButtonBase)) { CarWashButtonBase->SetSubLabel(CarWashSubText); }
	if (IsValid(SelectCharacterKey)) { SelectCharacterKey->SetLabel(SelectCharacterText); }
	if (IsValid(ChangeKey)) { ChangeKey->SetLabel(ChangeText); }
	if (IsValid(SavePlateButtonBase)) { SavePlateButtonBase->SetLabel(SavePlateText); }
	if (IsValid(CancelPlateButtonBase)) { CancelPlateButtonBase->SetLabel(CancelPlateText); }
}

void UGarageUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	CreateVMs();
	BindVMsToViews();
	SetupMenuButtons();
	CurrentButton = RideButtonBase;
	BindInputActions(); // E = select focused button, ESC = ride / exit, P = edit plate
	SetupPlateKeys();
	SetFooterMode(false);
	MenuSelectedHandle = UMenuButtonBase::OnAnyMenuButtonSelected.AddUObject(this, &ThisClass::HandleMenuButtonSelected);
}

void UGarageUserWidget::CreateVMs()
{
	// Model -> VMs (reference data)
	GarageVM = NewObject<UGarageVM>(this);
	if (IsValid(GarageVM))
	{
		GarageVM->SetMoney(StartMoney);
		GarageVM->SetReputation(StartReputation);
		GarageVM->SetFollowers(StartFollowers);
	}

	RepairVM = NewObject<UServiceVM>(this);
	if (IsValid(RepairVM))
	{
		RepairVM->SetPrice(RepairPrice);
		RepairVM->SetPercent(StartRepairPercent);
	}

	CarWashVM = NewObject<UServiceVM>(this);
	if (IsValid(CarWashVM))
	{
		CarWashVM->SetPrice(CarWashPrice);
		CarWashVM->SetPercent(StartCarWashPercent);
	}

	CarBuildVM = NewObject<UCarBuildVM>(this);
	if (IsValid(CarBuildVM))
	{
		CarBuildVM->SetBuildIndex(StartBuildIndex);
		CarBuildVM->SetCarName(StartCarName);
		CarBuildVM->SetCarClass(StartCarClass);
		CarBuildVM->SetCountry(StartCountry);
		CarBuildVM->SetRating(StartRating);
		CarBuildVM->SetPlateNumber(StartPlateNumber);
		CarBuildVM->SetPlateCountryCode(StartPlateCountryCode);
	}
}

void UGarageUserWidget::BindVMsToViews()
{
	if (IsValid(GlobalHeader))   { GlobalHeader->SetVM(GarageVM); }
	if (IsValid(MoneyStatUserWidget))      { MoneyStatUserWidget->SetVM(GarageVM); }
	if (IsValid(ReputationStatUserWidget)) { ReputationStatUserWidget->SetVM(GarageVM); }
	if (IsValid(FollowersStatUserWidget))  { FollowersStatUserWidget->SetVM(GarageVM); }
	if (IsValid(RepairButtonBase))   { RepairButtonBase->SetVM(RepairVM); }
	if (IsValid(CarWashButtonBase))  { CarWashButtonBase->SetVM(CarWashVM); }
	if (IsValid(CurrentBuildUserWidget))   { CurrentBuildUserWidget->SetVM(CarBuildVM); }
	if (IsValid(RepairPopup))
	{
		RepairPopup->SetVMs(GarageVM, RepairVM, CarBuildVM);
		RepairPopup->SetVisibility(ESlateVisibility::Collapsed); // hidden until Repair is pressed
		RepairPopup->OnRepaired.AddWeakLambda(this, [this]() { ShowStatusInfo(RepairCompleteText); });
		RepairPopup->OnClosed.AddWeakLambda(this, [this]() { if (IsValid(RepairButtonBase)) { RepairButtonBase->SetFocus(); } });
	}
	if (IsValid(KeepLastVehiclePopup))
	{
		KeepLastVehiclePopup->SetVisibility(ESlateVisibility::Collapsed); // hidden until Sell Car is blocked
		KeepLastVehiclePopup->OnClosed.AddWeakLambda(this, [this]() { if (IsValid(SellCarButtonBase)) { SellCarButtonBase->SetFocus(); } });
	}
}

void UGarageUserWidget::SetupMenuButtons()
{
	// Click -> handler; hover / focus -> current button for E.
	auto SetupButton = [this](UCommonButtonBase* B, void (ThisClass::*OnClick)())
	{
		if (!IsValid(B)) { return; }
		B->OnClicked().AddUObject(this, OnClick);
		ButtonHandlers.Add(B, OnClick);
		B->OnHovered().AddWeakLambda(this, [this, B] { HandleButtonFocused(B); });
		B->OnFocusReceived().AddWeakLambda(this, [this, B] { HandleButtonFocused(B); });
	};
	SetupButton(RideButtonBase,      &ThisClass::HandleRideClicked);
	SetupButton(SwapCarButtonBase,   &ThisClass::HandleSwapCarClicked);
	SetupButton(CustomizeButtonBase, &ThisClass::HandleCustomizeClicked);
	SetupButton(SellCarButtonBase,   &ThisClass::HandleSellCarClicked);
	SetupButton(RepairButtonBase,    &ThisClass::HandleRepairClicked);
	SetupButton(CarWashButtonBase,   &ThisClass::HandleCarWashClicked);
}

void UGarageUserWidget::BindInputActions()
{
	auto Bind = [this](const FDataTableRowHandle& Action, void (ThisClass::*Handler)())
	{
		if (!Action.IsNull()) { ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(Action, false, FSimpleDelegate::CreateUObject(this, Handler)))); }
	};
	Bind(SelectAction,    &ThisClass::HandleSelectAction);
	Bind(BackAction,      &ThisClass::HandleBackAction);
	Bind(EditPlateAction, &ThisClass::HandleEditPlateAction);

	if (IsValid(SelectKey)) { SelectKey->SetInputAction(SelectAction); }
	if (IsValid(ExitKey))   { ExitKey->SetInputAction(BackAction); }
	if (IsValid(CurrentBuildUserWidget)) { CurrentBuildUserWidget->SetPlateEditAction(EditPlateAction); }
}

void UGarageUserWidget::SetupPlateKeys()
{
	// Plate footer keys: each button is clicked by its own input row.
	auto BindPlateKey = [this](UShortcutButtonBase* Key, TFunction<void()> OnClick)
	{
		if (IsValid(Key)) { Key->OnClicked().AddWeakLambda(this, MoveTemp(OnClick)); }
	};
	auto EditPlate = [this](bool bMove, int32 Dir)
	{
		return [this, bMove, Dir]()
		{
			if (!bEditingPlate || IsPlateConfirmOpen() || !IsValid(CurrentBuildUserWidget)) { return; }
			UEditPlateNumberUserWidget* Edit = CurrentBuildUserWidget->GetEditPlateNumber();
			if (IsValid(Edit)) { bMove ? Edit->MoveSelection(Dir) : Edit->ChangeSelected(Dir); }
		};
	};
	BindPlateKey(NavLeftKey,            EditPlate(true, -1));
	BindPlateKey(SelectCharacterKey,    EditPlate(true, +1));
	BindPlateKey(NavUpKey,              EditPlate(false, +1));
	BindPlateKey(ChangeKey,             EditPlate(false, -1));
	BindPlateKey(SavePlateButtonBase,   [this]() { HandleSavePlate(); });
	BindPlateKey(CancelPlateButtonBase, [this]() { HandleCancelPlate(); });

	if (IsValid(PlateConfirmPopup)) { PlateConfirmPopup->OnConfirmed.AddUObject(this, &ThisClass::HandlePlateConfirmed); }
}

void UGarageUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	// RIDE is always the selected one when the screen opens.
	if (IsValid(RideButtonBase))
	{
		RideButtonBase->SelectExclusive();
		HandleMenuButtonSelected(RideButtonBase);
	}
}

void UGarageUserWidget::NativeDestruct()
{
	UMenuButtonBase::OnAnyMenuButtonSelected.Remove(MenuSelectedHandle);
	Super::NativeDestruct();
}

UMenuButtonBase* UGarageUserWidget::GetSelectedMenuButton() const
{
	for (UMenuButtonBase* B : GetMenuButtons())
	{
		if (IsValid(B) && B->GetSelected()) { return B; }
	}
	return nullptr;
}

TArray<UMenuButtonBase*> UGarageUserWidget::GetMenuButtons() const
{
	return { RideButtonBase, SwapCarButtonBase, CustomizeButtonBase, SellCarButtonBase };
}

void UGarageUserWidget::HandleMenuButtonSelected(UMenuButtonBase* Button)
{
	if (!IsValid(Button) || !GetMenuButtons().Contains(Button))
	{
		return; // not one of this screen's buttons
	}
	LastSelectedButton = Button;
	LastSelectedFrame = GFrameCounter;
	if (IsValid(ExitKey))
	{
		ExitKey->SetActionText(FText::Format(ExitGarageFormat, FText::FromString(ToTitleCase(Button->GetLabel().ToString()))));
	}
	UIPrint(FString::Printf(TEXT("Selected: %s"), *Button->GetLabel().ToString()));
}

void UGarageUserWidget::HandleButtonFocused(UCommonButtonBase* Button)
{
	CurrentButton = Button;
}

void UGarageUserWidget::HandleSelectAction()
{
	// "KEEP YOUR LAST VEHICLE" open -> E does nothing ("Cannot sell").
	if (IsValid(KeepLastVehiclePopup) && KeepLastVehiclePopup->IsActivated()) { return; }
	// Popup open -> E is the popup's Confirm, not the Garage's.
	if (IsValid(RepairPopup) && RepairPopup->IsActivated()) { RepairPopup->Confirm(); return; }
	if (IsPlateConfirmOpen()) { return; } // the popup has its own keys
	UIPrint(FString::Printf(TEXT("Input: Select [E] -> %s"), CurrentButton.IsValid() ? *CurrentButton->GetName() : TEXT("none")), FColor::Green);
	if (void (ThisClass::* const* Handler)() = ButtonHandlers.Find(CurrentButton)) { (this->**Handler)(); }
}

void UGarageUserWidget::HandleBackAction()
{
	// Popup open -> ESC is the popup's Cancel, not Exit Garage.
	if (IsValid(RepairPopup) && RepairPopup->IsActivated()) { RepairPopup->Cancel(); return; }
	if (IsValid(KeepLastVehiclePopup) && KeepLastVehiclePopup->IsActivated()) { KeepLastVehiclePopup->Cancel(); return; }
	if (bEditingPlate) { HandleCancelPlate(); return; }
	UMenuButtonBase* Sel = GetSelectedMenuButton();
	UIPrint(FString::Printf(TEXT("Input: Back [ESC] -> %s / Exit Garage"), IsValid(Sel) ? *ToTitleCase(Sel->GetLabel().ToString()) : TEXT("?")), FColor::Orange);
	OnMenuAction(ExitGarageActionName);
}

void UGarageUserWidget::HandleEditPlateAction()
{
	if (IsAnyPopupOpen()) { return; } // no plate editing behind a popup
	UIPrint(TEXT("Input: EditPlate [P] -> edit license plate"), FColor::Yellow);
	EnterPlateEdit();
}

void UGarageUserWidget::EnterPlateEdit()
{
	if (bEditingPlate) { return; }
	bEditingPlate = true;
	if (IsValid(GlobalHeader))
	{
		TitleBeforePlateEdit = GlobalHeader->GetTitle();
		GlobalHeader->SetTitle(EditPlateTitleText);
	}
	if (IsValid(CurrentBuildUserWidget)) { CurrentBuildUserWidget->BeginPlateEdit(); }
	SetFooterMode(true);
}

void UGarageUserWidget::ExitPlateEdit(bool bSave)
{
	if (!bEditingPlate) { return; }
	bEditingPlate = false;
	UIPrint(bSave ? TEXT("Edit plate: save") : TEXT("Edit plate: cancel"), bSave ? FColor::Green : FColor::Orange);
	if (IsValid(CurrentBuildUserWidget)) { CurrentBuildUserWidget->EndPlateEdit(bSave); }
	if (IsValid(GlobalHeader)) { GlobalHeader->SetTitle(GarageTitleText); }
	SetFooterMode(false);
	if (IsValid(RideButtonBase)) { RideButtonBase->SetFocus(); }
}

bool UGarageUserWidget::IsPlateConfirmOpen() const
{
	return IsValid(PlateConfirmPopup) && PlateConfirmPopup->IsActivated();
}

void UGarageUserWidget::HandleSavePlate()
{
	if (!bEditingPlate || !IsValid(CurrentBuildUserWidget) || !IsValid(CarBuildVM) || !IsValid(GarageVM)) { return; }
	if (IsPlateConfirmOpen()) { return; } // Enter does not confirm the popup

	const FString Plate = CurrentBuildUserWidget->GetEditedPlate();
	if (Plate == CarBuildVM->GetPlateNumber().ToString()) { ExitPlateEdit(false); return; } // not changed: nothing to buy

	if (!IsValid(PlateConfirmPopup))
	{
		UIPrint(TEXT("Edit plate: PlateConfirmPopup not bound in WBP_Garage"), FColor::Red);
		return;
	}

	PlateConfirmPopup->Setup(FText::FromString(ToTitleCase(CarBuildVM->GetCarName().ToString())), FText::FromString(Plate), GarageVM->GetMoney());
	PlateConfirmPopup->ActivateWidget();
	UWidget* Focus = PlateConfirmPopup->GetDesiredFocusTarget();
	if (IsValid(Focus)) { Focus->SetFocus(); }
}

void UGarageUserWidget::HandleCancelPlate()
{
	if (IsValid(PlateConfirmPopup) && PlateConfirmPopup->IsActivated()) { PlateConfirmPopup->Cancel(); }
	else { ExitPlateEdit(false); }
}

void UGarageUserWidget::HandlePlateConfirmed()
{
	if (!bEditingPlate || !IsValid(PlateConfirmPopup) || !IsValid(GarageVM)) { return; }
	const int32 Cost = PlateConfirmPopup->GetPrice();
	GarageVM->SetMoney(GarageVM->GetMoney() - Cost);
	ExitPlateEdit(true);
	ShowPlateSaved(Cost);
}

void UGarageUserWidget::SetFooterMode(bool bInPlateEdit)
{
	// Plate keys: visible only while editing (P).
	for (UWidget* W : TArray<UWidget*>{ NavLeftKey, SelectCharacterKey, NavUpKey, ChangeKey, SavePlateButtonBase, CancelPlateButtonBase })
	{
		if (IsValid(W)) { W->SetVisibility(bInPlateEdit ? ESlateVisibility::Visible : ESlateVisibility::Collapsed); }
	}

	// Normal footer hints (Select / Exit): hidden while editing, restored after.
	for (UWidget* W : TArray<UWidget*>{ SelectKey, ExitKey })
	{
		if (!IsValid(W)) { continue; }
		if (bInPlateEdit)
		{
			FooterVisibilityBeforePlateEdit.Add(W, W->GetVisibility());
			W->SetVisibility(ESlateVisibility::Collapsed);
		}
		else if (const ESlateVisibility* Old = FooterVisibilityBeforePlateEdit.Find(W))
		{
			W->SetVisibility(*Old);
		}
	}
	if (!bInPlateEdit) { FooterVisibilityBeforePlateEdit.Reset(); }
}

UWidget* UGarageUserWidget::NativeGetDesiredFocusTarget() const
{
	return RideButtonBase;
}

void UGarageUserWidget::HandleRideClicked()
{
	if (IsValid(RideButtonBase)) { RideButtonBase->SelectExclusive(); }
	UIPrint(TEXT("Button: Ride"));
	OnMenuAction(RideActionName);
}
int32 UGarageUserWidget::GetUsableVehicleCount() const
{
	int32 Count = 0;
	if (IsValid(CarsData))
	{
		for (const FCarInfo& Car : CarsData->Cars)
		{
			if (Car.bIsOwned && Car.bIsUsable) { ++Count; }
		}
	}
	return Count;
}

bool UGarageUserWidget::IsAnyPopupOpen() const
{
	return (IsValid(RepairPopup) && RepairPopup->IsActivated())
		|| (IsValid(KeepLastVehiclePopup) && KeepLastVehiclePopup->IsActivated());
}

bool UGarageUserWidget::SelectOrConfirm(UMenuButtonBase* Button)
{
	if (!IsValid(Button)) { return false; }
	const bool bSelectedThisFrame = LastSelectedButton.Get() == Button && LastSelectedFrame == GFrameCounter;
	if (Button->GetSelected() && !bSelectedThisFrame) { return true; }

	Button->SelectExclusive();
	UIPrint(FString::Printf(TEXT("Button: %s selected"), *Button->GetLabel().ToString()));
	return false;
}

void UGarageUserWidget::HandleSwapCarClicked()
{
	// 1st press (click or E) only selects SWAP CAR; pressing it again while selected opens Swap Car.
	if (!SelectOrConfirm(SwapCarButtonBase)) { return; }
	UIPrint(TEXT("Button: SwapCar -> open"));
	OnMenuAction(SwapCarActionName);
	OnSwapCarRequested.Broadcast();
}
void UGarageUserWidget::HandleCustomizeClicked()
{
	// 1st press only selects CUSTOMIZE; pressing it again while selected opens Customize.
	if (!SelectOrConfirm(CustomizeButtonBase)) { return; }
	UIPrint(TEXT("Button: Customize -> open"));
	OnMenuAction(CustomizeActionName);
	OnCustomizeRequested.Broadcast();
}
void UGarageUserWidget::HandleSellCarClicked()
{
	// 1st press only selects SELL CAR; pressing it again while selected opens Sell Car.
	if (!SelectOrConfirm(SellCarButtonBase)) { return; }

	// Only one usable vehicle -> it cannot be sold: show "KEEP YOUR LAST VEHICLE" instead of Sell Car.
	const int32 Usable = GetUsableVehicleCount();
	if (Usable <= 1 && IsValid(KeepLastVehiclePopup))
	{
		UIPrint(TEXT("Button: SellCar -> blocked (last usable vehicle)"), FColor::Orange);
		KeepLastVehiclePopup->SetUsableVehicleCount(Usable);
		KeepLastVehiclePopup->ActivateWidget();
		return;
	}
	UIPrint(TEXT("Button: SellCar -> open"));
	OnMenuAction(SellCarActionName);
	OnSellCarRequested.Broadcast();
}

void UGarageUserWidget::HandleRepairClicked()
{
	UIPrint(TEXT("Button: Repair"));
	if (IsValid(RepairVM) && RepairVM->GetPercent() >= 1.f)
	{
		UIPrint(TEXT("Repair: already at 100%"), FColor::Orange); // nothing to repair -> no popup
	}
	else if (IsValid(RepairPopup))
	{
		RepairPopup->ActivateWidget(); // popup handles the payment
	}
	else
	{
		TryBuyService(RepairVM, RepairCompleteText);
	}
	OnMenuAction(RepairActionName);
}

void UGarageUserWidget::HandleCarWashClicked()
{
	UIPrint(TEXT("Button: CarWash"));
	TryBuyService(CarWashVM, CarWashCompleteText);
	OnMenuAction(CarWashActionName);
}

void UGarageUserWidget::TryBuyService(UServiceVM* Service, const FText& DoneStatus)
{
	if (!IsValid(GarageVM) || !IsValid(Service)) { return; }
	if (GarageVM->GetMoney() < Service->GetPrice() || Service->GetPercent() >= 1.f) { return; }
	GarageVM->SetMoney(GarageVM->GetMoney() - Service->GetPrice());
	Service->SetPercent(1.f);
	ShowStatusInfo(DoneStatus);
}

void UGarageUserWidget::ShowStatusInfo(const FText& InStatus)
{
	if (IsValid(TextStatus)) { TextStatus->SetText(InStatus); }
	if (IsValid(ShowStatusInfoAnim)) { PlayAnimation(ShowStatusInfoAnim, 0.f, 1, EUMGSequencePlayMode::Forward); }
	UIPrint(InStatus.ToString(), FColor::Green);
}

void UGarageUserWidget::ShowPlateSaved(int32 Cost)
{
	if (IsValid(PlateCost)) { PlateCost->SetText(FText::FromString(EvnFormat::WithCommas(Cost))); } // "$" is in the WBP text
	if (IsValid(ShowPlateSavedAnim)) { PlayAnimation(ShowPlateSavedAnim, 0.f, 1, EUMGSequencePlayMode::Forward); }
}

#undef LOCTEXT_NAMESPACE
