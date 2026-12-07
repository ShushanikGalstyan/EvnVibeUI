#include "GaragePlayerController.h"
#include "CommonActivatableWidget.h"
#include "Blueprint/UserWidget.h"

AGaragePlayerController::AGaragePlayerController()
{
	ScreenClass = TSoftClassPtr<UCommonActivatableWidget>(
		FSoftObjectPath(TEXT("/Game/UI/Garage/WBP_Garage.WBP_Garage_C")));
	bShowMouseCursor = true;
}

void AGaragePlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController()) return;

	UClass* Class = ScreenClass.LoadSynchronous();
	if (!IsValid(Class))
	{
		UE_LOG(LogTemp, Error, TEXT("GaragePlayerController: ScreenClass not found"));
		return;
	}

	Screen = CreateWidget<UCommonActivatableWidget>(this, Class);
	if (!IsValid(Screen))
	{
		UE_LOG(LogTemp, Error, TEXT("GaragePlayerController: failed to create screen widget"));
		return;
	}
	Screen->AddToViewport();
	Screen->ActivateWidget();

	FInputModeUIOnly Mode;
	UWidget* Focus = Screen->GetDesiredFocusTarget();
	if (IsValid(Focus)) Mode.SetWidgetToFocus(Focus->TakeWidget());
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(Mode);
}
