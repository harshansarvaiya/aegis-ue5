using UnrealBuildTool;
using System.Collections.Generic;

public class AegisUE5Target : TargetRules
{
	public AegisUE5Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("AegisUE5");
	}
}
