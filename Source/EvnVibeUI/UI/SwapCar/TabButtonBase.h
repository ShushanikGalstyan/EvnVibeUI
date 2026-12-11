#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "TabButtonBase.generated.h"

class UTextBlock;

UENUM(BlueprintType)
enum class ESwapCarFilter : uint8 { All, Classic };

/** ALL / CLASSIC tab (label is set by the owner screen). Active tab = CommonButton "Selected" state (look comes from the button Style). */
UCLASS(Abstract)
class EVNVIBEUI_API UTabButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UTabButtonBase(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintPure) ESwapCarFilter GetFilter() const { return Filter; }
	UFUNCTION(BlueprintCallable) void SetLabel(const FText& InText);
	UFUNCTION(BlueprintCallable) void SetTabActive(bool bInActive);

protected:
	virtual void NativePreConstruct() override;
	void UpdateVisuals();

	UPROPERTY(EditAnywhere, Category = "Tab") ESwapCarFilter Filter = ESwapCarFilter::All;
	UPROPERTY(EditAnywhere, Category = "Tab") bool bTabActive = false;
	UPROPERTY(Transient) FText LabelText;

	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TextLabel;
};
