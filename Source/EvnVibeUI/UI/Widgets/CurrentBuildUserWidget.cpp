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
	if (LicensePlateUserWidget) LicensePlateUserWidget->SetVM(InVM);
}

void UCurrentBuildUserWidget::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

void UCurrentBuildUserWidget::Refresh()
{
	if (!VM) return;
	if (TextBuildIndex) TextBuildIndex->SetText(VM->GetBuildIndex());
	if (TextCarName)    TextCarName->SetText(VM->GetCarName());
	if (TextCarClass)   TextCarClass->SetText(VM->GetCarClass());
	if (TextCountry)    TextCountry->SetText(VM->GetCountry());
	if (TextRating)     TextRating->SetText(VM->GetRating());
}
