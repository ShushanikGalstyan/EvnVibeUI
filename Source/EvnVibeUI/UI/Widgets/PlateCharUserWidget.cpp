#include "PlateCharUserWidget.h"
#include "Components/TextBlock.h"

void UPlateCharUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetSelected(false);
}

void UPlateCharUserWidget::SetChar(TCHAR InChar)
{
	const FString& Allowed = GetAllowedChars();
	if (Allowed.IsEmpty()) { return; }
	int32 Index = INDEX_NONE;
	Allowed.FindChar(FChar::ToUpper(InChar), Index);
	Char = Allowed[FMath::Max(Index, 0)]; // not allowed -> the first one
	ApplyChar();
}

void UPlateCharUserWidget::Change(int32 Dir)
{
	const FString& Allowed = GetAllowedChars();
	const int32 Count = Allowed.Len();
	if (Count == 0) { return; }
	int32 Index = INDEX_NONE;
	Allowed.FindChar(Char, Index);
	Char = Allowed[((FMath::Max(Index, 0) + Dir) % Count + Count) % Count];
	ApplyChar();
}

void UPlateCharUserWidget::SetSelected(bool bInSelected)
{
	const ESlateVisibility Arrow = bInSelected ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden;
	if (IsValid(SizeBoxUp))   { SizeBoxUp->SetVisibility(Arrow); }
	if (IsValid(SizeBoxDown)) { SizeBoxDown->SetVisibility(Arrow); }
	if (IsValid(ImageLine))   { ImageLine->SetVisibility(Arrow); }
}

void UPlateCharUserWidget::ApplyChar()
{
	if (IsValid(TextNum)) { TextNum->SetText(FText::FromString(FString::Chr(Char))); }
}
