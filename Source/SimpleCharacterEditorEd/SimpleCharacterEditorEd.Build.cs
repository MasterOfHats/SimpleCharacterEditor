using UnrealBuildTool;

public class SimpleCharacterEditorEd : ModuleRules
{
	public SimpleCharacterEditorEd(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"CoreUObject",
			"Engine",
			"InputCore",
			"UnrealEd",
			"Slate",
			"SlateCore",
			"AssetDefinition",
			"PropertyEditor",
			"AdvancedPreviewScene",
			"SimpleCharacterEditor"
		});
	}
}
