// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ThirdPerson_Template : ModuleRules
{
	public ThirdPerson_Template(ReadOnlyTargetRules Target) : base(Target)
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
			"ThirdPerson_Template",
			"ThirdPerson_Template/Variant_Platforming",
			"ThirdPerson_Template/Variant_Platforming/Animation",
			"ThirdPerson_Template/Variant_Combat",
			"ThirdPerson_Template/Variant_Combat/AI",
			"ThirdPerson_Template/Variant_Combat/Animation",
			"ThirdPerson_Template/Variant_Combat/Gameplay",
			"ThirdPerson_Template/Variant_Combat/Interfaces",
			"ThirdPerson_Template/Variant_Combat/UI",
			"ThirdPerson_Template/Variant_SideScrolling",
			"ThirdPerson_Template/Variant_SideScrolling/AI",
			"ThirdPerson_Template/Variant_SideScrolling/Gameplay",
			"ThirdPerson_Template/Variant_SideScrolling/Interfaces",
			"ThirdPerson_Template/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
