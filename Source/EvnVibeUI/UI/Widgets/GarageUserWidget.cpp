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
#include "Components/TextBlock.h"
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
	if (MoneyStatUserWidget)      MoneyStatUserWidget->SetVM(GarageVM);
	if (ReputationStatUserWidget) ReputationStatUserWidget->SetVM(GarageVM);
	if (FollowersStatUserWidget)  FollowersStatUserWidget->SetVM(GarageVM);
	if (RepairButtonBase)   RepairButtonBase->SetVM(RepairVM);
	if (CarWashButtonBase)  CarWashButtonBase->SetVM(CarWashVM);
	if (CurrentBuildUserWidget)   CurrentBuildUserWidget->SetVM(CarBuildVM);

	// --- Input
	if (RideButtonBase)      RideButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleRideClicked);
	if (SwapCarButtonBase)   SwapCarButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleSwapCarClicked);
	if (CustomizeButtonBase) CustomizeButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleCustomizeClicked);
	if (SellCarButtonBase)   SellCarButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleSellCarClicked);
	if (RepairButtonBase)    RepairButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleRepairClicked);
	if (CarWashButtonBase)    CarWashButtonBase->OnClicked().AddUObject(this, &ThisClass::HandleCarWashClicked);

	// --- Common input: E = select focused button, ESC = ride / exit, P = edit plate
	static const TCHAR* DefaultTablePath = TEXT("/Game/UI/Input/DT_CommonInputActions.DT_CommonInputActions");
	for (FDataTableRowHandle* H : { &SelectAction, &BackAction, &EditPlateAction })
	{
		if (!H->DataTable) H->DataTable = LoadObject<UDataTable>(nullptr, DefaultTablePath);
	}
	for (UCommonButtonBase* B : TArray<UCommonButtonBase*>{ RideButtonBase, SwapCarButtonBase, CustomizeButtonBase, SellCarButtonBase, RepairButtonBase, CarWashButtonBase })
	{
		if (!B) continue;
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

	if (SelectKey) SelectKey->SetInputAction(SelectAction);
	if (ExitKey)   ExitKey->SetInputAction(BackAction);
	if (CurrentBuildUserWidget && CurrentBuildUserWidget->GetLicensePlate())
		CurrentBuildUserWidget->GetLicensePlate()->SetEditAction(EditPlateAction);

	MenuSelectedHandle = UMenuButtonBase::OnAnyMenuButtonSelected.AddUObject(this, &ThisClass::HandleMenuButtonSelected);
}

void UGarageUserWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	// RIDE is always the selected one when the screen opens.
	if (RideButtonBase)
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
		if (B && B->GetSelected()) return B;
	}
	return nullptr;
}

void UGarageUserWidget::HandleMenuButtonSelected(UMenuButtonBase* Button)
{
	if (!Button || (Button != RideButtonBase && Button != SwapCarButtonBase && Button != CustomizeButtonBase && Button != SellCarButtonBase))
	{
		return; // not one of this screen's buttons
	}
	if (ExitKey)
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
	UMenuButtonBase* Sel = GetSelectedMenuButton();
	UIPrint(FString::Printf(TEXT("Input: Back [ESC] -> %s / Exit Garage"), Sel ? *ToTitleCase(Sel->GetLabel().ToString()) : TEXT("?")), FColor::Orange);
	OnMenuAction(TEXT("ExitGarage"));
}

void UGarageUserWidget::HandleEditPlateAction()
{
	UIPrint(TEXT("Input: EditPlate [P] -> edit license plate"), FColor::Yellow);
	if (CurrentBuildUserWidget && CurrentBuildUserWidget->GetLicensePlate())
		CurrentBuildUserWidget->GetLicensePlate()->BeginEdit();
}

UWidget* UGarageUserWidget::NativeGetDesiredFocusTarget() const
{
	return RideButtonBase;
}

void UGarageUserWidget::HandleRideClicked()
{
	if (RideButtonBase) RideButtonBase->SelectExclusive();
	UIPrint(TEXT("Button: Ride"));
	OnMenuAction(TEXT("Ride"));
}
void UGarageUserWidget::HandleSwapCarClicked()
{
	if (SwapCarButtonBase) SwapCarButtonBase->SelectExclusive();
	UIPrint(TEXT("Button: SwapCar"));
	OnMenuAction(TEXT("SwapCar"));
}
void UGarageUserWidget::HandleCustomizeClicked()
{
	if (CustomizeButtonBase) CustomizeButtonBase->SelectExclusive();
	UIPrint(TEXT("Button: Customize"));
	OnMenuAction(TEXT("Customize"));
}
void UGarageUserWidget::HandleSellCarClicked()
{
	if (SellCarButtonBase) SellCarButtonBase->SelectExclusive();
	UIPrint(TEXT("Button: SellCar"));
	OnMenuAction(TEXT("SellCar"));
}

void UGarageUserWidget::HandleRepairClicked()
{
	UIPrint(TEXT("Button: Repair"));
	if (GarageVM && RepairVM && GarageVM->GetMoney() >= RepairVM->GetPrice() && RepairVM->GetPercent() < 1.f)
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
	if (GarageVM && CarWashVM && GarageVM->GetMoney() >= CarWashVM->GetPrice() && CarWashVM->GetPercent() < 1.f)
	{
		GarageVM->SetMoney(GarageVM->GetMoney() - CarWashVM->GetPrice());
		CarWashVM->SetPercent(1.f);
		ShowStatusInfo(LOCTEXT("CarWashComplete", "Car wash complete"));
	}
	OnMenuAction(TEXT("CarWash"));
}

void UGarageUserWidget::ShowStatusInfo(const FText& InStatus)
{
	if (TextStatus) TextStatus->SetText(InStatus);
	if (ShowStatusInfoAnim) PlayAnimation(ShowStatusInfoAnim, 0.f, 1, EUMGSequencePlayMode::Forward);
	UIPrint(InStatus.ToString(), FColor::Green);
}

#undef LOCTEXT_NAMESPACE
