// Copyright Just Wingin It Games

using UnrealBuildTool;
using System.Collections.Generic;

public class AFeb25EditorTarget : TargetRules
{
	public AFeb25EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.AddRange( new string[] { "AFeb25Editor", "AFeb25" } );
		// RegisterModulesCreatedByRider();
	}

	// private void RegisterModulesCreatedByRider()
	// {
	// 	ExtraModuleNames.AddRange(new string[] { "AFeb25Editor" });
	// }
}
