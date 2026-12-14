using UnrealBuildTool;

/** Editor-only helpers (used from Python scripts to build Widget Blueprints). */
public class EvnVibeUITools : ModuleRules
{
	public EvnVibeUITools(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
		PrivateDependencyModuleNames.AddRange(new string[] { "UMG", "UMGEditor", "UnrealEd", "Kismet", "AssetRegistry", "Slate", "SlateCore", "DeveloperSettings" });
	}
}
