#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/** 传送门核心插件专属日志类别，供后续渲染、穿越、物理与重力子模块统一输出日志 */
SEAMLESSPORTALCORE_API DECLARE_LOG_CATEGORY_EXTERN(LogSeamlessPortal, Log, All);

/**
 * SeamlessPortalCore 运行时插件模块入口类
 */
class FSeamlessPortalCoreModule : public IModuleInterface
{
public:
	/** 模块加载时初始化回调 */
	virtual void StartupModule() override;

	/** 模块卸载时清理回调 */
	virtual void ShutdownModule() override;
};
