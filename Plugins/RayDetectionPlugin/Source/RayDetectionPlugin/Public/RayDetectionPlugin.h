// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// 声明模块
class FRayDetectionPluginModule : public IModuleInterface
{
public:
	// 模块加载时调用
	virtual void StartupModule() override;

	// 模块卸载时调用
	virtual void ShutdownModule() override;
};
