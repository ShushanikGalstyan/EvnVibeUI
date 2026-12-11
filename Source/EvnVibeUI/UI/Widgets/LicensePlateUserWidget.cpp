#include "LicensePlateUserWidget.h"
#include "UI/VMs/CarBuildVM.h"
#include "UI/Common/EvnMVVM.h"
#include "UI/Common/UIDebug.h"
#include "UI/Widgets/KeyHintUserWidget.h"
#include "Components/TextBlock.h"
#include "Components/EditableText.h"
#include "CommonUITypes.h"

void ULicensePlateUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (IsValid(EditableTextPlate)) { EditableTextPlate->OnTextCommitted.AddDynamic(this, &ThisClass::HandleCommitted); }
}

void ULicensePlateUserWidget::SetVM(UCarBuildVM* InVM)
{
	EvnMVVM::UnbindAll(VM, this);
	VM = InVM;
	EvnMVVM::BindAll(VM, this, [this] { Refresh(); });
}

void ULicensePlateUserWidget::NativeDestruct()
{
	EvnMVVM::UnbindAll(VM, this);
	Super::NativeDestruct();
}

void ULicensePlateUserWidget::Refresh()
{
	if (!IsValid(VM)) { return; }
	if (IsValid(TextPlate)) { TextPlate->SetText(VM->GetPlateNumber()); }
	if (IsValid(EditableTextPlate) && !EditableTextPlate->HasKeyboardFocus())
	{
		EditableTextPlate->SetText(VM->GetPlateNumber());
	}
	if (IsValid(TextCountryCode)) { TextCountryCode->SetText(VM->GetPlateCountryCode()); }
}

void ULicensePlateUserWidget::SetEditAction(const FDataTableRowHandle& InAction)
{
	if (IsValid(EditKey)) { EditKey->SetInputAction(InAction); }
}

void ULicensePlateUserWidget::BeginEdit()
{
	if (IsValid(EditableTextPlate)) { EditableTextPlate->SetKeyboardFocus(); }
}

void ULicensePlateUserWidget::HandleCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	UIPrint(FString::Printf(TEXT("LicensePlate committed: %s"), *Text.ToString()), FColor::Yellow);
	if (!IsValid(VM)) { return; }
	if (CommitMethod == ETextCommit::OnCleared) { Refresh(); return; }
	FString S = Text.ToString().ToUpper().TrimStartAndEnd().Left(MaxLength);
	VM->SetPlateNumber(FText::FromString(S)); // View -> VM
}
