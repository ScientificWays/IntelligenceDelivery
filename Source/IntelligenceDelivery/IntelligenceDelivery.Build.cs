// Scientific Ways

using UnrealBuildTool;

public class IntelligenceDelivery : ModuleRules
{
	public IntelligenceDelivery(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.AddRange(new string[]
		{
			
		});
				
		
		PrivateIncludePaths.AddRange(new string[]
		{
			
		});
		
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
            //"CoreUObject",
			//"Engine",
            "NetCore",
			"PhysicsCore",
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
            "Networking",
            "Steamworks",
            "ChaosVehicles",
		});

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "CoreUObject",
            "Engine",
		});

        DynamicallyLoadedModuleNames.AddRange(new string[]
        {
            "OnlineSubsystemNull",
            "OnlineSubsystemSteam",
		});
	}
}
