// Scientific Ways

using UnrealBuildTool;
using System.Collections.Generic;

public class IntelligenceDeliveryTarget : TargetRules
{
	public IntelligenceDeliveryTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("IntelligenceDelivery");

        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

        bUsesSteam = true;
    }
}
