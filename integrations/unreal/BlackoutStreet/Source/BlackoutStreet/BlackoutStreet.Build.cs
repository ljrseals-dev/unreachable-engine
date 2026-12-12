// Copyright (c) 2026 Blackout Street Project. All rights reserved.

using UnrealBuildTool;

public class BlackoutStreet : ModuleRules
{
	public BlackoutStreet(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"AIModule",
			"NavigationSystem",
			"UMG",
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"NetCore"
		});

		// Replication-ready from day one (server-authoritative GAS)
		PublicDefinitions.Add("BLACKOUT_REPLICATION=1");
	}
}
