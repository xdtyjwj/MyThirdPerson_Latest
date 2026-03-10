// Copyright Epic Games, Inc. All Rights Reserved.

#include "RayDetectionPlugin.h"

#define LOCTEXT_NAMESPACE "FRayDetectionPluginModule"

// 模块启动：初始化插件
void FRayDetectionPluginModule::StartupModule()
{
	// 插件初始化逻辑可以在这里添加
}

// 模块关闭：清理插件
void FRayDetectionPluginModule::ShutdownModule()
{
	// 插件清理逻辑可以在这里添加
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FRayDetectionPluginModule, RayDetectionPlugin)
