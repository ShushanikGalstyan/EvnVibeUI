using UnrealBuildTool;

/** Editor-only helpers: Armenian glyphs for the editor font. */
public class EvnVibeUITools : ModuleRules
{
	public EvnVibeUITools(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore", "DeveloperSettings" });
	}
}
