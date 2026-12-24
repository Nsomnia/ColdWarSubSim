// ColdWarSubSim — module build rules (skeleton, UE 5.8).
// TODO (M0): verify module dependencies in the editor. Oceanology /
// Cesium / NWH modules are added here when those plugins are installed.

using UnrealBuildTool;

public class ColdWarSubSim : ModuleRules
{
	public ColdWarSubSim(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"UMG"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore"
		});

		// Uncomment when the plugins are installed (see Docs/09-Tech-Stack.md):
		// PublicDependencyModuleNames.Add("Water");
		// PublicDependencyModuleNames.Add("CesiumRuntime");
	}
}
