#pragma once

#include "CoreMinimal.h"
#include "PaintFinish.generated.h"

/** Paint finish (FINISH column on the Customize screen). */
UENUM(BlueprintType)
enum class EPaintFinish : uint8
{
	Solid,
	Metallic,
	Matte,
	Pearl
};

namespace PaintFinish
{
	/** "Solid" / "Metallic" / "Matte" / "Pearl" */
	EVNVIBEUI_API FText GetDisplayName(EPaintFinish InFinish);
}
