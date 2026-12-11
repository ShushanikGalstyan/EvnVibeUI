#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GaragePlayerController.generated.h"

class UCommonActivatableWidget;

/** Shows the main screen (Garage / Swap Car) on Play. */
UCLASS(Config = Game)
class EVNVIBEUI_API AGaragePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AGaragePlayerController();

protected:
	virtual void BeginPlay() override;

	/** Root screen. Set in Config/DefaultGame.ini. */
	UPROPERTY(Config, EditAnywhere, Category = "UI")
	TSoftClassPtr<UCommonActivatableWidget> ScreenClass;

	UPROPERTY(Transient)
	TObjectPtr<UCommonActivatableWidget> Screen;
};
