#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

/** Editor tools module: adds Armenian glyphs to the editor UI font. */
class FEvnVibeUIToolsModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	/** Adds ArmenianFont (Project Settings) as a sub-font of the editor default font. */
	void AddEditorArmenianFont();

	FDelegateHandle PostEngineInitHandle;
};
