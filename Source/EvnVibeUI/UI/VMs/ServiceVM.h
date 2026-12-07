#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "ServiceVM.generated.h"

/** One maintenance service (Repair / Car Wash). */
UCLASS(BlueprintType)
class EVNVIBEUI_API UServiceVM : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetPrice(int32 V)    { UE_MVVM_SET_PROPERTY_VALUE(Price, V); }
	UFUNCTION(BlueprintCallable) void SetPercent(float V)  { UE_MVVM_SET_PROPERTY_VALUE(Percent, FMath::Clamp(V, 0.f, 1.f)); }

	int32 GetPrice() const { return Price; }
	float GetPercent() const { return Percent; }

private:
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess))
	int32 Price = 0;

	/** 0..1 */
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess))
	float Percent = 0.f;
};
