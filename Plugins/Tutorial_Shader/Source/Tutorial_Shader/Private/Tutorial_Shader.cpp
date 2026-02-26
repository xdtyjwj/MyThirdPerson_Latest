// Copyright Epic Games, Inc. All Rights Reserved.

#include "Tutorial_Shader.h"

#include "ShaderCore.h"
#include "Misc/Paths.h"

#define LOCTEXT_NAMESPACE "FTutorial_ShaderModule"

void FTutorial_ShaderModule::StartupModule()
{
	FString ShaderDir = FPaths::Combine(FPaths::ProjectPluginsDir(), TEXT("Tutorial_Shader"), TEXT("Shaders"));
	AddShaderSourceDirectoryMapping(TEXT("/Plugin/Tutorial_Shader"), ShaderDir);
}

void FTutorial_ShaderModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FTutorial_ShaderModule, Tutorial_Shader)