#include "CurrentBuildUserWidget.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Common/EvnMVVM.h"
#include "UI/Widgets/LicensePlateUserWidget.h"
#include "Components/TextBlock.h"

void UCurrentBuildUserWidget::SetVM(UCarBuildVM* InVM)
{
	EvnMVVM::UnbindAll(VM, this);
	VM = InVM;
	EvnMVVM::BindAll(VM, this, [this] { Refresh(); });
	if (IsValid(LicensePlateUserWidget)) LicensePlateUserWidget->SetVM(InVM);
}

void UCurrentBuildUserWidget::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

void UCurrentBuildUserWidget::Refresh()
{
	if (!IsValid(VM)) return;
	if (IsValid(TextBuildIndex)) TextBuildIndex->SetText(VM->GetBuildIndex());
	if (IsValid(TextCarName))    TextCarName->SetText(VM->GetCarName());
	if (IsValid(TextCarClass))   TextCarClass->SetText(VM->GetCarClass());
	if (IsValid(TextCountry))    TextCountry->SetText(VM->GetCountry());
	if (IsValid(TextRating))     TextRating->SetText(VM->GetRating());
}
