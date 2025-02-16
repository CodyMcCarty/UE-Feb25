// Copyright Epic Games, Inc. All Rights Reserved.

#include "SandCore.h"

#define LOCTEXT_NAMESPACE "FSandCoreModule"

void FSandCoreModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FSandCoreModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FSandCoreModule, SandCore)