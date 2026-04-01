// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class LAB04 : ModuleRules
{
	public LAB04(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
	}
}
