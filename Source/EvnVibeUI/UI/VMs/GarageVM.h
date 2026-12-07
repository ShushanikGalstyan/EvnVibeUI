#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "GarageVM.generated.h"

/** Top bar stats: Money / Reputation / Followers. */
UCLASS(BlueprintType)
class EVNVIBEUI_API UGarageVM : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetMoney(int32 V)        { UE_MVVM_SET_PROPERTY_VALUE(Money, V); }
	UFUNCTION(BlueprintCallable) void SetReputation(float V)   { UE_MVVM_SET_PROPERTY_VALUE(Reputation, V); }
	UFUNCTION(BlueprintCallable) void SetFollowers(int32 V)    { UE_MVVM_SET_PROPERTY_VALUE(Followers, V); }

	int32 GetMoney() const { return Money; }
	float GetReputation() const { return Reputation; }
	int32 GetFollowers() const { return Followers; }

private:
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess))
	int32 Money = 0;

	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess))
	float Reputation = 0.f;

	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess))
	int32 Followers = 0;
};
