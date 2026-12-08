#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CarInfo.h"
#include "CarDataAsset.generated.h"

/** All cars of the player's collection (DA_Cars). Card order = array order. */
UCLASS(BlueprintType)
class EVNVIBEUI_API UCarDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cars", meta = (TitleProperty = "CarName"))
	TArray<FCarInfo> Cars;
};
