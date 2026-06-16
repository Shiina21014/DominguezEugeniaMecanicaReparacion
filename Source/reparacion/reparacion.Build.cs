// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class reparacion : ModuleRules
{
	public reparacion(ReadOnlyTargetRules Target) : base(Target)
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
			"reparacion",
			"reparacion/Variant_Platforming",
			"reparacion/Variant_Platforming/Animation",
			"reparacion/Variant_Combat",
			"reparacion/Variant_Combat/AI",
			"reparacion/Variant_Combat/Animation",
			"reparacion/Variant_Combat/Gameplay",
			"reparacion/Variant_Combat/Interfaces",
			"reparacion/Variant_Combat/UI",
			"reparacion/Variant_SideScrolling",
			"reparacion/Variant_SideScrolling/AI",
			"reparacion/Variant_SideScrolling/Gameplay",
			"reparacion/Variant_SideScrolling/Interfaces",
			"reparacion/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
