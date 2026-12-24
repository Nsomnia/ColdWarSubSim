// ColdWarSubSim — module build rules (skeleton, UE 5.8).
// TODO (M0): verify module dependencies in the editor. Oceanology /
// Cesium / NWH modules are added here when those plugins are installed.

using UnrealBuildTool;

public class ColdWarSubSim : ModuleRules
{
	public ColdWarSubSim(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Flat module layout with topic subfolders: make module-root-relative includes
		// like "Geo/GeodeticPosition.h" resolve from every header and source file.
		PublicIncludePaths.Add(ModuleDirectory);

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"UMG",
			"AIModule",
			"NavigationSystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore"
		});

		// Water is the built-in engine plugin (enabled in .uproject) backing the
		// M1 ocean slice via UOceanManager (WTR-01/WTR-02). CesiumRuntime is added
		// only when DEC-01/DEC-04 says so (see Docs/09-Tech-Stack.md).
		PublicDependencyModuleNames.Add("Water");
	}
}
