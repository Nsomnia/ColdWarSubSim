// ColdWarSubSim — game target (skeleton, UE 5.8).
// TODO (M0 desktop verification): confirm these target rules generate
// and build in the editor; record the exact engine version when verified.

using UnrealBuildTool;
using System.Collections.Generic;

public class ColdWarSubSimTarget : TargetRules
{
	public ColdWarSubSimTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ColdWarSubSim");
	}
}
