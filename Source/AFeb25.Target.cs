// Copyright Just Wingin It Games

using UnrealBuildTool;
using System.Collections.Generic;

public class AFeb25Target : TargetRules
{
	public AFeb25Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;

		ExtraModuleNames.AddRange( new string[] { "AFeb25" } );
		// RegisterModulesCreatedByRider();
	}

	// private void RegisterModulesCreatedByRider()
	// {
	// 	ExtraModuleNames.AddRange(new string[] { "AFeb25Editor" });
	// }
}
