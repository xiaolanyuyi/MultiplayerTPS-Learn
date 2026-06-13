// Copyright Epic Games, Inc. All Rights Reserved.

#include "MultiplayerSessions.h"

#define LOCTEXT_NAMESPACE "FMultiplayerSessionsModule"

/**
 * 模块启动入口。
 * 当模块被加载到内存时执行此函数。
 * 对于动态加载的模块，此函数在加载时被调用。
 */
void FMultiplayerSessionsModule::StartupModule()
{
	// 此代码将在模块加载到内存后执行；确切时机在 .uplugin 文件中按模块指定
}

/**
 * 模块关闭出口。
 * 在引擎关闭期间调用以清理模块资源。
 * 对于支持动态重载的模块，此函数在卸载前被调用。
 */
void FMultiplayerSessionsModule::ShutdownModule()
{
	// 此函数在关闭期间被调用以清理模块
}

#undef LOCTEXT_NAMESPACE

/**
 * 实现模块类，将 FMultiplayerSessionsModule 注册到引擎模块系统。
 * 第一个参数为模块类，第二个参数为模块名称（需与 .uplugin 中一致）。
 */
IMPLEMENT_MODULE(FMultiplayerSessionsModule, MultiplayerSessions)
