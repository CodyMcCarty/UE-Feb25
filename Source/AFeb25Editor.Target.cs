// Copyright Just Wingin It Games

using UnrealBuildTool;
using System.Collections.Generic;

public class AFeb25EditorTarget : TargetRules
{
	public AFeb25EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;

		ExtraModuleNames.AddRange( new string[] { "AFeb25" } );
	}
}
