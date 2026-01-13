// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GoodSimSimulator : ModuleRules
{
	public GoodSimSimulator(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",
			// Mass Modules
			"MassEntity",
			"MassCommon",       // Базовые фрагменты
			"MassMovement",     // Движение (заменяет MassGameplay)
			"MassActors",
			"MassSpawner",
			"MassRepresentation",
			"MassSignals",
			"StructUtils"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });
	}
}