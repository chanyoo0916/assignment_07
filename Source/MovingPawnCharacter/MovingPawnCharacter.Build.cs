// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MovingPawnCharacter : ModuleRules
{
	public MovingPawnCharacter(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
