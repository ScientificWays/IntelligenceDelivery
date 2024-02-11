// Scientific Ways

using UnrealBuildTool;

public class IntelligenceDelivery : ModuleRules
{
	public IntelligenceDelivery(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(
		new string[]
		{
			"IntelligenceDelivery"
		});

		PrivateIncludePaths.AddRange(new string[]
		{
			
		});
		
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			//"CoreUObject",
			//"Engine",
			"EngineSettings",
            "Projects",
			"PhysicsCore",
            "Slate",
			"UMG",
			"CommonUI",
			"MovieScene",
            "MoviePlayer",
			"LevelSequence",
            "InputCore",
            "EnhancedInput",
            "GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
            "AIModule",
            "Navmesh",
			"NavigationSystem",
			"Niagara",
            "ChaosVehicles",
            "AudioExtensions",
            "AudioMixer",
            "MetasoundEngine",
            "NetCore",
            "OnlineSubsystem",
			"OnlineSubsystemUtils",
			"Networking",
			"Steamworks",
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
