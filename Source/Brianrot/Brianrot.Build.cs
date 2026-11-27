// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Brianrot : ModuleRules
{
	public Brianrot(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Brianrot",
			"Brianrot/Variant_Platforming",
			"Brianrot/Variant_Platforming/Animation",
			"Brianrot/Variant_Combat",
			"Brianrot/Variant_Combat/AI",
			"Brianrot/Variant_Combat/Animation",
			"Brianrot/Variant_Combat/Gameplay",
			"Brianrot/Variant_Combat/Interfaces",
			"Brianrot/Variant_Combat/UI",
			"Brianrot/Variant_SideScrolling",
			"Brianrot/Variant_SideScrolling/AI",
			"Brianrot/Variant_SideScrolling/Gameplay",
			"Brianrot/Variant_SideScrolling/Interfaces",
			"Brianrot/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
