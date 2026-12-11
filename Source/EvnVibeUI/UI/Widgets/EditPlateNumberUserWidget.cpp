#include "EditPlateNumberUserWidget.h"
#include "UI/Widgets/PlateCharUserWidget.h"
#include "Components/TextBlock.h"

void UEditPlateNumberUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (IsValid(PlateLetter1)) { PlateLetter1->bIsLetter = true; }
	if (IsValid(PlateLetter2)) { PlateLetter2->bIsLetter = true; }
	UpdateSelection();
}

TArray<UPlateCharUserWidget*> UEditPlateNumberUserWidget::GetChars() const
{
	TArray<UPlateCharUserWidget*> Out;
	for (UPlateCharUserWidget* C : { PlateNumber1.Get(), PlateNumber2.Get(), PlateLetter1.Get(), PlateLetter2.Get(), PlateNumber3.Get(), PlateNumber4.Get(), PlateNumber5.Get() })
	{
		if (IsValid(C)) { Out.Add(C); }
	}
	return Out;
}

void UEditPlateNumberUserWidget::SetPlate(const FString& InPlate)
{
	const FString Clean = InPlate.Replace(TEXT(" "), TEXT(""));
	const TArray<UPlateCharUserWidget*> Chars = GetChars();
	for (int32 i = 0; i < Chars.Num(); ++i)
	{
		Chars[i]->SetChar(Clean.IsValidIndex(i) ? Clean[i] : TEXT('?'));
	}
	SelectedIndex = 0;
	UpdateSelection();
}

FString UEditPlateNumberUserWidget::GetPlate() const
{
	FString Out;
	const TArray<UPlateCharUserWidget*> Chars = GetChars();
	for (int32 i = 0; i < Chars.Num(); ++i)
	{
		if (GroupStarts.Contains(i)) { Out.AppendChar(TEXT(' ')); }
		Out.AppendChar(Chars[i]->GetChar());
	}
	return Out;
}

void UEditPlateNumberUserWidget::SetCountryCode(const FText& InCode)
{
	if (IsValid(TextCountryCode)) { TextCountryCode->SetText(InCode); }
}

void UEditPlateNumberUserWidget::MoveSelection(int32 Dir)
{
	const int32 Num = GetChars().Num();
	if (Num == 0) { return; }
	SelectedIndex = (SelectedIndex + Dir % Num + Num) % Num;
	UpdateSelection();
}

void UEditPlateNumberUserWidget::ChangeSelected(int32 Dir)
{
	const TArray<UPlateCharUserWidget*> Chars = GetChars();
	if (Chars.IsValidIndex(SelectedIndex)) { Chars[SelectedIndex]->Change(Dir); }
}

void UEditPlateNumberUserWidget::UpdateSelection()
{
	const TArray<UPlateCharUserWidget*> Chars = GetChars();
	for (int32 i = 0; i < Chars.Num(); ++i) { Chars[i]->SetSelected(i == SelectedIndex); }
}
