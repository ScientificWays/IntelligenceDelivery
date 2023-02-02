// Scientific Ways

using UnrealBuildTool;

public class IntelligenceDelivery : ModuleRules
{
	public IntelligenceDelivery(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
				"Core",
				"NetCore",
				"PhysicsCore",
				"CoreUObject",
				"Engine",
				"EngineSettings",
				"AudioExtensions",
				"Projects",
				"InputCore",
				"Slate",
				"UMG",
				"EnhancedInput",
				"GameplayAbilities",
				"GameplayTags",
				"GameplayTasks",
				"AIModule",
                "Navmesh",
                "NavigationSystem",
				"Niagara",
				"OnlineSubsystem",
				"OnlineSubsystemUtils",
				"ChaosVehicles"
			});
		DynamicallyLoadedModuleNames.Add("OnlineSubsystemNull");
		DynamicallyLoadedModuleNames.Add("OnlineSubsystemSteam");
	}
}
