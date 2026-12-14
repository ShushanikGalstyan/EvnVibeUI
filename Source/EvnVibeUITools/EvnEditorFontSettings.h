#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "EvnEditorFontSettings.generated.h"

class UFontFace;

/** Project Settings -> Editor -> Evn Editor Fonts: extra glyphs for the editor's own UI font. */
UCLASS(Config = Editor, DefaultConfig, meta = (DisplayName = "Evn Editor Fonts"))
class EVNVIBEUITOOLS_API UEvnEditorFontSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	virtual FName GetCategoryName() const override { return TEXT("Editor"); }

	/** Font used by the editor UI (Translation Editor, Details, Content Browser) for Armenian letters. Restart the editor after changing. */
	UPROPERTY(Config, EditAnywhere, Category = "Fonts") TSoftObjectPtr<UFontFace> ArmenianFont;

	/** Unicode ranges drawn with ArmenianFont (inclusive). */
	UPROPERTY(Config, EditAnywhere, Category = "Fonts") TArray<FInt32Range> ArmenianCharacterRanges;

	/** Typeface name of the added sub-font. */
	UPROPERTY(Config, EditAnywhere, Category = "Fonts") FName TypefaceName;
};
