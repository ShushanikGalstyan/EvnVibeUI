#include "PlateCharUserWidget.h"
#include "Components/TextBlock.h"

void UPlateCharUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetSelected(false);
}

void UPlateCharUserWidget::SetChar(TCHAR InChar)
{
	InChar = FChar::ToUpper(InChar);
	const bool bValid = bIsLetter ? (InChar >= TEXT('A') && InChar <= TEXT('Z')) : (InChar >= TEXT('0') && InChar <= TEXT('9'));
	Char = bValid ? InChar : (bIsLetter ? TEXT('A') : TEXT('0'));
	ApplyChar();
}

void UPlateCharUserWidget::Change(int32 Dir)
{
	const TCHAR First = bIsLetter ? TEXT('A') : TEXT('0');
	const int32 Count = bIsLetter ? 26 : 10;
	const int32 Index = ((Char - First + Dir) % Count + Count) % Count;
	Char = static_cast<TCHAR>(First + Index);
	ApplyChar();
}

void UPlateCharUserWidget::SetSelected(bool bInSelected)
{
	const ESlateVisibility Arrow = bInSelected ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden;
	if (IsValid(SizeBoxUp))   SizeBoxUp->SetVisibility(Arrow);
	if (IsValid(SizeBoxDown)) SizeBoxDown->SetVisibility(Arrow);
	if (IsValid(ImageLine))   ImageLine->SetVisibility(Arrow);
}

void UPlateCharUserWidget::ApplyChar()
{
	if (IsValid(TextNum)) TextNum->SetText(FText::FromString(FString::Chr(Char)));
}
