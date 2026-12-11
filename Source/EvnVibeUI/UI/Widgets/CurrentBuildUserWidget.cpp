#include "CurrentBuildUserWidget.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Common/EvnMVVM.h"
#include "UI/Widgets/LicensePlateUserWidget.h"
#include "UI/Widgets/EditPlateNumberUserWidget.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"

void UCurrentBuildUserWidget::SetVM(UCarBuildVM* InVM)
{
	EvnMVVM::UnbindAll(VM, this);
	VM = InVM;
	EvnMVVM::BindAll(VM, this, [this] { Refresh(); });
	if (IsValid(LicensePlateUserWidget)) { LicensePlateUserWidget->SetVM(InVM); }
}

void UCurrentBuildUserWidget::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

void UCurrentBuildUserWidget::Refresh()
{
	if (!IsValid(VM)) { return; }
	if (IsValid(TextBuildIndex)) { TextBuildIndex->SetText(VM->GetBuildIndex()); }
	if (IsValid(TextCarName))    { TextCarName->SetText(VM->GetCarName()); }
	if (IsValid(TextCarClass))   { TextCarClass->SetText(VM->GetCarClass()); }
	if (IsValid(TextCountry))    { TextCountry->SetText(VM->GetCountry()); }
	if (IsValid(TextRating))     { TextRating->SetText(VM->GetRating()); }
}

void UCurrentBuildUserWidget::BeginPlateEdit()
{
	if (IsValid(EditPlateNumber) && IsValid(VM))
	{
		EditPlateNumber->SetPlate(VM->GetPlateNumber().ToString());
		EditPlateNumber->SetCountryCode(VM->GetPlateCountryCode());
	}
	if (IsValid(WidgetSwitcherPlate)) { WidgetSwitcherPlate->SetActiveWidgetIndex(EditPlateIndex); }
}

void UCurrentBuildUserWidget::EndPlateEdit(bool bSave)
{
	if (bSave && IsValid(EditPlateNumber) && IsValid(VM))
	{
		VM->SetPlateNumber(FText::FromString(EditPlateNumber->GetPlate()));
	}
	if (IsValid(WidgetSwitcherPlate)) { WidgetSwitcherPlate->SetActiveWidgetIndex(LicensePlateIndex); }
}

void UCurrentBuildUserWidget::SetPlateEditAction(const FDataTableRowHandle& InAction)
{
	if (IsValid(LicensePlateUserWidget)) { LicensePlateUserWidget->SetEditAction(InAction); }
}

FString UCurrentBuildUserWidget::GetEditedPlate() const
{
	return IsValid(EditPlateNumber) ? EditPlateNumber->GetPlate() : FString();
}
