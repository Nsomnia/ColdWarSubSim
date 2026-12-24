// ColdWarSubSim — editor target (skeleton, UE 5.8).
// TODO (M0 desktop verification): confirm these target rules generate
// and build in the editor; record the exact engine version when verified.

using UnrealBuildTool;
using System.Collections.Generic;

public class ColdWarSubSimEditorTarget : TargetRules
{
	public ColdWarSubSimEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ColdWarSubSim");
	}
}
