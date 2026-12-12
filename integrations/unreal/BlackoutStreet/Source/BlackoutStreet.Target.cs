// Copyright (c) 2026 Blackout Street Project. All rights reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class BlackoutStreetTarget : TargetRules
{
	public BlackoutStreetTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("BlackoutStreet");
	}
}
