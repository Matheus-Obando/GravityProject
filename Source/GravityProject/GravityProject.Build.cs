// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GravityProject : ModuleRules
{
	public GravityProject(ReadOnlyTargetRules Target) : base(Target)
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
			"GravityFields",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { "SlateCore" });

		PublicIncludePaths.AddRange(new string[] {
			"GravityProject",
			"GravityProject/Variant_Platforming",
			"GravityProject/Variant_Platforming/Animation",
			"GravityProject/Variant_Combat",
			"GravityProject/Variant_Combat/AI",
			"GravityProject/Variant_Combat/Animation",
			"GravityProject/Variant_Combat/Gameplay",
			"GravityProject/Variant_Combat/Interfaces",
			"GravityProject/Variant_Combat/UI",
			"GravityProject/Variant_SideScrolling",
			"GravityProject/Variant_SideScrolling/AI",
			"GravityProject/Variant_SideScrolling/Gameplay",
			"GravityProject/Variant_SideScrolling/Interfaces",
			"GravityProject/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
