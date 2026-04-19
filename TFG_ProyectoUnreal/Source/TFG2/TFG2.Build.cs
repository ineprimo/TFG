// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TFG2 : ModuleRules
{
	public TFG2(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"HTTP",
			"Json",
			"JsonUtilities"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"TFG2",
			"TFG2/Variant_Platforming",
			"TFG2/Variant_Platforming/Animation",
			"TFG2/Variant_Combat",
			"TFG2/Variant_Combat/AI",
			"TFG2/Variant_Combat/Animation",
			"TFG2/Variant_Combat/Gameplay",
			"TFG2/Variant_Combat/Interfaces",
			"TFG2/Variant_Combat/UI",
			"TFG2/Variant_SideScrolling",
			"TFG2/Variant_SideScrolling/AI",
			"TFG2/Variant_SideScrolling/Gameplay",
			"TFG2/Variant_SideScrolling/Interfaces",
			"TFG2/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
