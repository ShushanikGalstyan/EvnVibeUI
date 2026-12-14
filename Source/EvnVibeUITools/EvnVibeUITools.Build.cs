using UnrealBuildTool;

/** Editor-only helpers: Armenian glyphs for the editor font, Widget Blueprint builder library. */
public class EvnVibeUITools : ModuleRules
{
	public EvnVibeUITools(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
		PrivateDependencyModuleNames.AddRange(new string[] { "UMG", "UMGEditor", "UnrealEd", "Kismet", "AssetRegistry", "Slate", "SlateCore", "DeveloperSettings" });
	}
}
