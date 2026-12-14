#include "EvnVibeUIToolsModule.h"
#include "EvnEditorFontSettings.h"
#include "Engine/FontFace.h"
#include "Fonts/CompositeFont.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/CoreDelegates.h"
#include "Rendering/SlateRenderer.h"
#include "Styling/CoreStyle.h"

void FEvnVibeUIToolsModule::StartupModule()
{
	PostEngineInitHandle = FCoreDelegates::GetOnPostEngineInit().AddRaw(this, &FEvnVibeUIToolsModule::AddEditorArmenianFont);
}

void FEvnVibeUIToolsModule::ShutdownModule()
{
	FCoreDelegates::GetOnPostEngineInit().Remove(PostEngineInitHandle);
}

void FEvnVibeUIToolsModule::AddEditorArmenianFont()
{
	const UEvnEditorFontSettings* Settings = GetDefault<UEvnEditorFontSettings>();
	if (!IsValid(Settings))
	{
		return;
	}
	const UFontFace* Face = Settings->ArmenianFont.LoadSynchronous();
	if (!IsValid(Face) || Settings->ArmenianCharacterRanges.IsEmpty())
	{
		return;
	}

	// The editor default font is shared and const; the sub-font only adds glyphs it does not have.
	FCompositeFont& EditorFont = const_cast<FCompositeFont&>(FCoreStyle::GetDefaultFont().Get());
	FCompositeSubFont& SubFont = EditorFont.SubTypefaces.AddDefaulted_GetRef();
	SubFont.CharacterRanges = Settings->ArmenianCharacterRanges;
	FTypefaceEntry& Entry = SubFont.Typeface.Fonts.AddDefaulted_GetRef();
	Entry.Name = Settings->TypefaceName;
	Entry.Font = FFontData(Face);

	if (FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().GetRenderer()->FlushFontCache(TEXT("Evn: Armenian editor font"));
	}
}
