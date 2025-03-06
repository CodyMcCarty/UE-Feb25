// Copyright Just Wingin It Games

#pragma once

#include "Modules/ModuleManager.h"

class FCommonishGameModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
