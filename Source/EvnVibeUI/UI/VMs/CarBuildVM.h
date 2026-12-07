#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "CarBuildVM.generated.h"

/** Right panel: current build + license plate. */
UCLASS(BlueprintType)
class EVNVIBEUI_API UCarBuildVM : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable) void SetBuildIndex(FText V)       { UE_MVVM_SET_PROPERTY_VALUE(BuildIndex, V); }
	UFUNCTION(BlueprintCallable) void SetCarName(FText V)          { UE_MVVM_SET_PROPERTY_VALUE(CarName, V); }
	UFUNCTION(BlueprintCallable) void SetCarClass(FText V)         { UE_MVVM_SET_PROPERTY_VALUE(CarClass, V); }
	UFUNCTION(BlueprintCallable) void SetCountry(FText V)          { UE_MVVM_SET_PROPERTY_VALUE(Country, V); }
	UFUNCTION(BlueprintCallable) void SetRating(FText V)           { UE_MVVM_SET_PROPERTY_VALUE(Rating, V); }
	UFUNCTION(BlueprintCallable) void SetPlateNumber(FText V)      { UE_MVVM_SET_PROPERTY_VALUE(PlateNumber, V); }
	UFUNCTION(BlueprintCallable) void SetPlateCountryCode(FText V) { UE_MVVM_SET_PROPERTY_VALUE(PlateCountryCode, V); }

	FText GetBuildIndex() const { return BuildIndex; }
	FText GetCarName() const { return CarName; }
	FText GetCarClass() const { return CarClass; }
	FText GetCountry() const { return Country; }
	FText GetRating() const { return Rating; }
	FText GetPlateNumber() const { return PlateNumber; }
	FText GetPlateCountryCode() const { return PlateCountryCode; }

private:
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess)) FText BuildIndex;
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess)) FText CarName;
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess)) FText CarClass;
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess)) FText Country;
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess)) FText Rating;
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess)) FText PlateNumber;
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess)) FText PlateCountryCode;
};
