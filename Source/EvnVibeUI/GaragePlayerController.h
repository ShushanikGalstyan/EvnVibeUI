#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GaragePlayerController.generated.h"

class UCommonActivatableWidget;

/** Shows the main screen (Garage / Swap Car) on Play. */
UCLASS()
class EVNVIBEUI_API AGaragePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AGaragePlayerController();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSoftClassPtr<UCommonActivatableWidget> ScreenClass;

	UPROPERTY(Transient)
	TObjectPtr<UCommonActivatableWidget> Screen;
};
