#include "GarageUserWidget.h"
#include "UI/VMs/GarageVM.h"
#include "UI/VMs/ServiceVM.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Common/UIDebug.h"
#include "UI/Widgets/MenuButtonBase.h"
#include "UI/Widgets/ServiceButtonBase.h"
#include "UI/Widgets/StatUserWidget.h"
#include "UI/Widgets/LicensePlateUserWidget.h"
#include "UI/Widgets/KeyHintUserWidget.h"
#include "UI/Widgets/CurrentBuildUserWidget.h"
#include "UI/Widgets/RepairPopupUserWidget.h"
#include "UI/Widgets/KeepLastVehiclePopupUserWidget.h"
#include "UI/SwapCar/CarDataAsset.h"
#include "UI/Widgets/GlobalHeaderUserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Components/SizeBox.h"
#include "Animation/WidgetAnimation.h"
#include "Input/CommonUIInputTypes.h"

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

UGarageUserWidget::UGarageUserWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Default CommonUI input actions (DT_CommonInputActions: Select=E, Back=Escape, EditPlate=P)
	UDataTable* Table = LoadObject<UDataTable>(nullptr, TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions"), nullptr, LOAD_NoWarn | LOAD_Quiet);
	SelectAction.DataTable    = Table; SelectAction.RowName    = TEXT("Select");
	BackAction.DataTable      = Table; BackAction.RowName      = TEXT("Back");
	EditPlateAction.DataTable = Table; EditPlateAction.RowName = TEXT("EditPlate");
}

void UGarageUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (IsValid(SizeBoxRepairIssue)) SizeBoxRepairIssue->SetVisibility(ESlateVisibility::Collapsed);
}

void UGarageUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// --- Model -> VMs (reference data)
	GarageVM = NewObject<UGarageVM>(this);
	GarageVM->SetMoney(490272);
	GarageVM->SetReputation(1.47f);
	GarageVM->SetFollowers(50);

	RepairVM = NewObject<UServiceVM>(this);
	RepairVM->SetPrice(1800);
	RepairVM->SetPercent(0.92f);

	CarWashVM = NewObject<UServiceVM>(this);
	CarWashVM->SetPrice(250);
	CarWashVM->SetPercent(0.64f);

	CarBuildVM = NewObject<UCarBuildVM>(this);
	CarBuildVM->SetBuildIndex(LOCTEXT("BuildIdx", "01 / YOUR CURRENT BUILD"));
	CarBuildVM->SetCarName(LOCTEXT("CarName", "LADA PRIORA"));
	CarBuildVM->SetCarClass(LOCTEXT("CarClass", "STARTER / CLASS D"));
	CarBuildVM->SetCountry(LOCTEXT("Country", "RUS"));
	CarBuildVM->SetRating(LOCTEXT("Rating", "D 100"));
	CarBuildVM->SetPlateNumber(LOCTEXT("Plate", "68 SF 569"));
	CarBuildVM->SetPlateCountryCode(LOCTEXT("PlateCC", "AM"));

	// --- VMs -> Views
	// Header may have any instance name in WBP_Garage -> find it by class if the name did not bind.
	if (!IsValid(GlobalHeaderUserWidget) && WidgetTree)
	{
		WidgetTree->ForEachWidget([this](UWidget* W)
		{
			if (!IsValid(GlobalHeaderUserWidget)) GlobalHeaderUserWidget = Cast<UGlobalHeaderUserWidget>(W);
		});
	}
	if (IsValid(GlobalHeaderUserWidget))   GlobalHeaderUserWidget->SetVM(GarageVM);
	if (IsValid(MoneyStatUserWidget))      MoneyStatUserWidget->SetVM(GarageVM);
	if (IsValid(ReputationStatUserWidget)) ReputationStatUserWidget->SetVM(GarageVM);
	if (IsValid(FollowersStatUserWidget))  FollowersStatUserWidget->SetVM(GarageVM);
	if (IsValid(RepairButtonBase))   RepairButtonBase->SetVM(RepairVM);
	if (IsValid(CarWashButtonBase))  CarWashButtonBase->SetVM(CarWashVM);
	if (IsValid(CurrentBuildUserWidget))   CurrentBuildUserWidget->SetVM(CarBuildVM);
	if (IsValid(RepairPopup))
	{
		RepairPopup->SetVMs(GarageVM, RepairVM, CarBuildVM);
		RepairPopup->SetVisibility(ESlateVisibility::Collapsed); // hidden until Repair is pressed
		RepairPopup->OnRepaired.AddWeakLambda(this, [this]() { ShowStatusInfo(LOCTEXT("RepairComplete", "Repair complete")); });
		RepairPopup->OnClosed.AddWeakLambda(this, [this]() { if (IsValid(RepairButtonBase)) RepairButtonBase->SetFocus(); });
	}
	if (WidgetTree)
	{
		WidgetTree->ForEachWidget([this](UWidget* W)
		{
			if (!KeepLastVehiclePopup) KeepLastVehiclePopup = Cast<UKeepLastVehiclePopupUserWidget>(W);
		});
	}
	if (IsValid(KeepLastVehiclePopup))
	{
		KeepLastVehiclePopup->SetVisibility(ESlateVisibility::Collapsed); // hidden until Sell Car is blocked
		KeepLastVehiclePopup->OnClosed.AddWeakLambda(this, [this]() { if (IsValid(SellCarButtonBase)) SellCarButtonBase->SetFocus(); });
	}
	if (!CarsData)
	{
		CarsData = LoadObject<UCarDataAsset>(nullptr, TEXT("/Game/UI/DataAssets/DA_Cars.DA_Cars"));
	}

	// --- Input
	if (IsValid(RideButtonBase))      RideButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleRideClicked);
	if (IsValid(SwapCarButtonBase))   SwapCarButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleSwapCarClicked);
	if (IsValid(CustomizeButtonBase)) CustomizeButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleCustomizeClicked);
	if (IsValid(SellCarButtonBase))   SellCarButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleSellCarClicked);
	if (IsValid(RepairButtonBase))    RepairButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleRepairClicked);
	if (IsValid(CarWashButtonBase))    CarWashButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleCarWashClicked);

	// --- Common input: E = select focused button, ESC = ride / exit, P = edit plate
	static const TCHAR* DefaultTablePath = TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions");
	for (FDataTableRowHandle* H : { &SelectAction, &BackAction, &EditPlateAction })
	{
		if (!H->DataTable) H->DataTable = LoadObject<UDataTable>(nullptr, DefaultTablePath);
	}
	for (UCommonButtonBase* B : TArray<UCommonButtonBase*>{ RideButtonBase, SwapCarButtonBase, CustomizeButtonBase, SellCarButtonBase, RepairButtonBase, CarWashButtonBase })
	{
		if (!IsValid(B)) continue;
		B->OnHovered().AddWeakLambda(this, [this, B] { HandleButtonFocused(B); });
		B->OnFocusReceived().AddWeakLambda(this, [this, B] { HandleButtonFocused(B); });
	}
	CurrentButton = RideButtonBase;

	if (!SelectAction.IsNull())
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(SelectAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleSelectAction))));
	if (!BackAction.IsNull())
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(BackAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBackAction))));
	if (!EditPlateAction.IsNull())
		ActionHandles.Add(RegisterUIActionBinding(FBindUIActionArgs(EditPlateAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleEditPlateAction))));

	if (IsValid(SelectKey)) SelectKey->SetInputAction(SelectAction);
	if (IsValid(ExitKey))   ExitKey->SetInputAction(BackAction);
	if (IsValid(CurrentBuildUserWidget) && IsValid(CurrentBuildUserWidget->GetLicensePlate()))
		CurrentBuildUserWidget->GetLicensePlate()->SetEditAction(EditPlateAction);

	MenuSelectedHandle = UMenuButtonBase::OnAnyMenuButtonSelected.AddUObject(this, &ThisClass::HandleMenuButtonSelected);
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
	for (UMenuButtonBase* B : { RideButtonBase.Get(), SwapCarButtonBase.Get(), CustomizeButtonBase.Get(), SellCarButtonBase.Get() })
	{
		if (IsValid(B) && B->GetSelected()) return B;
	}
	return nullptr;
}

void UGarageUserWidget::HandleMenuButtonSelected(UMenuButtonBase* Button)
{
	if (!IsValid(Button) || (Button != RideButtonBase && Button != SwapCarButtonBase && Button != CustomizeButtonBase && Button != SellCarButtonBase))
	{
		return; // not one of this screen's buttons
	}
	LastSelectedButton = Button;
	LastSelectedFrame = GFrameCounter;
	if (IsValid(ExitKey))
	{
		ExitKey->SetActionText(FText::Format(INVTEXT("{0} / Exit Garage"), FText::FromString(ToTitleCase(Button->GetLabel().ToString()))));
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
	if (IsValid(KeepLastVehiclePopup) && KeepLastVehiclePopup->IsActivated()) return;
	// Popup open -> E is the popup's Confirm, not the Garage's.
	if (IsValid(RepairPopup) && RepairPopup->IsActivated()) { RepairPopup->Confirm(); return; }
	UIPrint(FString::Printf(TEXT("Input: Select [E] -> %s"), CurrentButton.IsValid() ? *CurrentButton->GetName() : TEXT("none")), FColor::Green);
	UCommonButtonBase* B = CurrentButton.Get();
	if      (B == RideButtonBase)      HandleRideClicked();
	else if (B == SwapCarButtonBase)   HandleSwapCarClicked();
	else if (B == CustomizeButtonBase) HandleCustomizeClicked();
	else if (B == SellCarButtonBase)   HandleSellCarClicked();
	else if (B == RepairButtonBase)    HandleRepairClicked();
	else if (B == CarWashButtonBase)   HandleCarWashClicked();
}

void UGarageUserWidget::HandleBackAction()
{
	// Popup open -> ESC is the popup's Cancel, not Exit Garage.
	if (IsValid(RepairPopup) && RepairPopup->IsActivated()) { RepairPopup->Cancel(); return; }
	if (IsValid(KeepLastVehiclePopup) && KeepLastVehiclePopup->IsActivated()) { KeepLastVehiclePopup->Cancel(); return; }
	UMenuButtonBase* Sel = GetSelectedMenuButton();
	UIPrint(FString::Printf(TEXT("Input: Back [ESC] -> %s / Exit Garage"), IsValid(Sel) ? *ToTitleCase(Sel->GetLabel().ToString()) : TEXT("?")), FColor::Orange);
	OnMenuAction(TEXT("ExitGarage"));
}

void UGarageUserWidget::HandleEditPlateAction()
{
	if (IsAnyPopupOpen()) return; // no plate editing behind a popup
	UIPrint(TEXT("Input: EditPlate [P] -> edit license plate"), FColor::Yellow);
	if (IsValid(CurrentBuildUserWidget) && IsValid(CurrentBuildUserWidget->GetLicensePlate()))
		CurrentBuildUserWidget->GetLicensePlate()->BeginEdit();
}

UWidget* UGarageUserWidget::NativeGetDesiredFocusTarget() const
{
	return RideButtonBase;
}

void UGarageUserWidget::HandleRideClicked()
{
	if (IsValid(RideButtonBase)) RideButtonBase->SelectExclusive();
	UIPrint(TEXT("Button: Ride"));
	OnMenuAction(TEXT("Ride"));
}
int32 UGarageUserWidget::GetUsableVehicleCount() const
{
	int32 Count = 0;
	if (IsValid(CarsData))
	{
		for (const FCarInfo& Car : CarsData->Cars) if (Car.bIsOwned && Car.bIsUsable) ++Count;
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
	if (!IsValid(Button)) return false;
	const bool bSelectedThisFrame = LastSelectedButton.Get() == Button && LastSelectedFrame == GFrameCounter;
	if (Button->GetSelected() && !bSelectedThisFrame) return true;

	Button->SelectExclusive();
	UIPrint(FString::Printf(TEXT("Button: %s selected"), *Button->GetLabel().ToString()));
	return false;
}

void UGarageUserWidget::HandleSwapCarClicked()
{
	// 1st press (click or E) only selects SWAP CAR; pressing it again while selected opens Swap Car.
	if (!SelectOrConfirm(SwapCarButtonBase)) return;
	UIPrint(TEXT("Button: SwapCar -> open"));
	OnMenuAction(TEXT("SwapCar"));
	OnSwapCarRequested.Broadcast();
}
void UGarageUserWidget::HandleCustomizeClicked()
{
	// 1st press only selects CUSTOMIZE; pressing it again while selected opens Customize.
	if (!SelectOrConfirm(CustomizeButtonBase)) return;
	UIPrint(TEXT("Button: Customize -> open"));
	OnMenuAction(TEXT("Customize"));
	OnCustomizeRequested.Broadcast();
}
void UGarageUserWidget::HandleSellCarClicked()
{
	// 1st press only selects SELL CAR; pressing it again while selected opens Sell Car.
	if (!SelectOrConfirm(SellCarButtonBase)) return;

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
	OnMenuAction(TEXT("SellCar"));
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
	else if (IsValid(GarageVM) && IsValid(RepairVM) && GarageVM->GetMoney() >= RepairVM->GetPrice() && RepairVM->GetPercent() < 1.f)
	{
		GarageVM->SetMoney(GarageVM->GetMoney() - RepairVM->GetPrice());
		RepairVM->SetPercent(1.f);
		ShowStatusInfo(LOCTEXT("RepairComplete", "Repair complete"));
	}
	OnMenuAction(TEXT("Repair"));
}

void UGarageUserWidget::HandleCarWashClicked()
{
	UIPrint(TEXT("Button: CarWash"));
	if (IsValid(GarageVM) && IsValid(CarWashVM) && GarageVM->GetMoney() >= CarWashVM->GetPrice() && CarWashVM->GetPercent() < 1.f)
	{
		GarageVM->SetMoney(GarageVM->GetMoney() - CarWashVM->GetPrice());
		CarWashVM->SetPercent(1.f);
		ShowStatusInfo(LOCTEXT("CarWashComplete", "Car wash complete"));
	}
	OnMenuAction(TEXT("CarWash"));
}

void UGarageUserWidget::ShowStatusInfo(const FText& InStatus)
{
	if (IsValid(TextStatus)) TextStatus->SetText(InStatus);
	if (IsValid(ShowStatusInfoAnim)) PlayAnimation(ShowStatusInfoAnim, 0.f, 1, EUMGSequencePlayMode::Forward);
	UIPrint(InStatus.ToString(), FColor::Green);
}

#undef LOCTEXT_NAMESPACE
