// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BoyAdventure_Lab02 : ModuleRules
{
	public BoyAdventure_Lab02(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "HeadMountedDisplay" });
	}
}
