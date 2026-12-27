// ColdWarSubSimTests — automation tests plugin module (developer tool).
using UnrealBuildTool;

public class ColdWarSubSimTests : ModuleRules
{
	public ColdWarSubSimTests(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"ColdWarSubSim",
			"Water"
		});

		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.Add("UnrealEd");
		}
	}
}
