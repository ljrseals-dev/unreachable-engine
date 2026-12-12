// Copyright (c) 2026 Blackout Street Project. All rights reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class BlackoutStreetEditorTarget : TargetRules
{
	public BlackoutStreetEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("BlackoutStreet");
	}
}
