// Copyright Just Wingin It Games

using UnrealBuildTool;

public class AFeb25 : ModuleRules
{
	public AFeb25(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", 
			"CoreUObject", 
			"Engine",
			"AIModule",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"InputCore",
			"ModularGameplay",
			"NetCommon",
			"NetCore",
			"UMG",
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"CommonishGame",
			"CommonUI",
			"EnhancedInput",
			"ModularGameplayActors", 
		});

		// Uncomment if you are using Slate UI
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
