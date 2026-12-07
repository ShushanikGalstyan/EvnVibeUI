#include "EvnVibeUIGameModeBase.h"
#include "GaragePlayerController.h"

AEvnVibeUIGameModeBase::AEvnVibeUIGameModeBase()
{
	PlayerControllerClass = AGaragePlayerController::StaticClass();
	DefaultPawnClass = nullptr;
}
