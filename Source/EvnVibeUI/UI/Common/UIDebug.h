#pragma once

#include "CoreMinimal.h"
#include "Engine/Engine.h"

/** On-screen + log message for UI input/debug. */
inline void UIPrint(const FString& Msg, const FColor& Color = FColor::Cyan)
{
	if (IsValid(GEngine)) { GEngine->AddOnScreenDebugMessage(-1, 4.f, Color, Msg); }
	UE_LOG(LogTemp, Display, TEXT("[UI] %s"), *Msg);
}
