// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

/**
 * FMultiplayerSessionsModule
 *
 * 多人联机会话插件的主模块类。
 * 负责模块的启动和关闭逻辑，作为整个插件的入口点。
 * 该模块封装了 Online Subsystem 的会话管理功能，
 * 提供创建、查找、加入、销毁和启动会话的接口。
 */
class FMultiplayerSessionsModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	
	/**
	 * 模块启动时调用。
	 * 在此处执行模块初始化操作，如注册设置、加载资源等。
	 */
	virtual void StartupModule() override;
	
	/**
	 * 模块关闭时调用。
	 * 在此处执行清理操作，如释放资源、保存状态等。
	 */
	virtual void ShutdownModule() override;
};
