using UnrealBuildTool;
using System.Collections.Generic;

public class AegisUE5EditorTarget : TargetRules
{
	public AegisUE5EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("AegisUE5");
	}
}
