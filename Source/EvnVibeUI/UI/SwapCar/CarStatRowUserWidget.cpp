#include "CarStatRowUserWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

void UCarStatRowUserWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (IsValid(TextLabel) && !Label.IsEmpty()) { TextLabel->SetText(Label); }
}

void UCarStatRowUserWidget::SetValue(const FText& InValue, float InPercent)
{
	if (IsValid(TextValue))        { TextValue->SetText(InValue); }
	if (IsValid(ProgressBarValue)) { ProgressBarValue->SetPercent(FMath::Clamp(InPercent, 0.f, 1.f)); }
}
