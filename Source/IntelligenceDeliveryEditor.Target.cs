// Scientific Ways

using UnrealBuildTool;
using System.Collections.Generic;

public class IntelligenceDeliveryEditorTarget : TargetRules
{
	public IntelligenceDeliveryEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V4;
		ExtraModuleNames.Add("IntelligenceDelivery");
		ExtraModuleNames.Add("Redaktor");

        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
    }
}
