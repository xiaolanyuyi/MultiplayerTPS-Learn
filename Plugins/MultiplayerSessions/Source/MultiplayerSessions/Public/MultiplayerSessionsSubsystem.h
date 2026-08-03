// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "MultiplayerSessionsSubsystem.generated.h"

// ============================================================================
// 自定义委托声明
//
// 这些委托用于将 Online Subsystem 的回调结果转发给上层 UI（如 Menu 类），
// 使 UI 层无需直接依赖 Online Session Interface。
// ============================================================================

/** 会话创建完成委托（动态，可在蓝图绑定） */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMultiplayerOnCreateSessionComplete, bool, bWasSuccessful);

/** 会话查找完成委托（多播，C++ 绑定） */
DECLARE_MULTICAST_DELEGATE_TwoParams(FMultiplayerOnFindSessionsComplete, const TArray<FOnlineSessionSearchResult>& SessionResults, bool bWasSuccessful);

/** 会话加入完成委托（多播，C++ 绑定） */ 
DECLARE_MULTICAST_DELEGATE_OneParam(FMultiplayerOnJoinSessionComplete, EOnJoinSessionCompleteResult::Type Result);

/** 会话销毁完成委托（动态，可在蓝图绑定） */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMultiplayerOnDestroySessionComplete, bool, bWasSuccessful);

/** 会话启动完成委托（动态，可在蓝图绑定） */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMultiplayerOnStartSessionComplete, bool, bWasSuccessful);

/**
 * UMultiplayerSessionsSubsystem
 *
 * 多人联机会话子系统，继承自 UGameInstanceSubsystem。
 * 封装了 Online Subsystem Session Interface 的完整生命周期管理，
 * 包括会话的创建、查找、加入、销毁和启动。
 *
 * 职责：
 *   - 初始化并持有 IOnlineSessionPtr 接口
 *   - 将 Online Subsystem 的原生委托转换为项目自定义委托（FMultiplayerOn*）
 *   - 自动清理已绑定的委托句柄
 *   - 与 UMenu 等 UI 类解耦，通过自定义委托进行通信
 *
 * 使用方式：
 *   1. 通过 UGameInstance::GetSubsystem<UMultiplayerSessionsSubsystem>() 获取实例
 *   2. 绑定自定义委托获取操作结果
 *   3. 调用 CreateSession / FindSessions / JoinSession 等接口
 */
UCLASS()
class MULTIPLAYERSESSIONS_API UMultiplayerSessionsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UMultiplayerSessionsSubsystem();

	// ========================================================================
	// 公共接口 —— 由 UI 层（如 Menu）调用
	// ========================================================================

	/**
	 * 创建新会话。
	 * 如果已有同名会话（NAME_GameSession），先销毁再创建。
	 *
	 * @param NumPublicConnections 公共连接数
	 * @param MatchType 比赛类型标识，存储在会话设置中供搜索时匹配
	 */
	void CreateSession(int32 NumPublicConnections, FString MatchType);

	/**
	 * 查找可用会话。
	 * 搜索启用了 Presence 的公开会话。
	 * 可选按 MatchType 过滤（Steam 会将其作为 lobby 数据字符串过滤条件），
	 * 避免搜索结果被其他使用相同 AppId 的游戏会话污染。
	 *
	 * @param MaxSearchResults 最大搜索结果数量
	 * @param MatchType 比赛类型标识，为空时不进行过滤
	 */
	void FindSessions(int32 MaxSearchResults, FString MatchType = TEXT(""));

	/**
	 * 加入指定会话。
	 *
	 * @param SessionResult 要加入的会话搜索结果
	 */
	void JoinSession(const FOnlineSessionSearchResult& SessionResult);

	/** 销毁当前会话（当前为空实现） */
	void DestroySession();

	/** 启动当前会话（当前为空实现） */
	void StartSession();

	// ========================================================================
	// 自定义委托 —— 供 Menu 等 UI 类绑定回调
	// ========================================================================

	/** 会话创建完成时广播 */
	FMultiplayerOnCreateSessionComplete MultiplayerOnCreateSessionComplete;

	/** 会话查找完成时广播 */
	FMultiplayerOnFindSessionsComplete MultiplayerOnFindSessionsComplete;

	/** 会话加入完成时广播 */
	FMultiplayerOnJoinSessionComplete MultiplayerOnJoinSessionComplete;

	/** 会话销毁完成时广播 */
	FMultiplayerOnDestroySessionComplete MultiplayerOnDestroySessionComplete;

	/** 会话启动完成时广播 */
	FMultiplayerOnStartSessionComplete MultiplayerOnStartSessionComplete;

protected:
	// ========================================================================
	// Online Subsystem 原生回调 —— 将结果转换为自定义委托广播
	// ========================================================================

	/**
	 * Online Subsystem 会话创建完成回调。
	 * 清理委托句柄后广播 MultiplayerOnCreateSessionComplete。
	 */
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);

	/**
	 * Online Subsystem 会话查找完成回调。
	 * 清理委托句柄，检查结果数量，广播 MultiplayerOnFindSessionsComplete。
	 */
	void OnFindSessionsComplete(bool bWasSuccessful);

	/**
	 * Online Subsystem 会话加入完成回调。
	 * 清理委托句柄后广播 MultiplayerOnJoinSessionComplete。
	 */
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);

	/**
	 * Online Subsystem 会话销毁完成回调。
	 * 当前为空实现，可扩展用于资源清理。
	 */
	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

	/**
	 * Online Subsystem 会话启动完成回调。
	 * 当前为空实现，可扩展用于游戏开始逻辑。
	 */
	void OnStartSessionComplete(FName SessionName, bool bWasSuccessful);

private:
	// ========================================================================
	// 内部状态
	// ========================================================================

	/** Online Subsystem 会话接口指针 */
	IOnlineSessionPtr SessionInterface;

	/** 最近一次创建的会话设置（持有引用以防止被 GC） */
	TSharedPtr<FOnlineSessionSettings> LastSessionSettings;

	/** 最近一次搜索的会话结果（持有引用以防止被 GC） */
	TSharedPtr<FOnlineSessionSearch> LastSessionSearch;

	// --- 委托对象及句柄 ---

	/** 会话创建完成委托对象 */
	FOnCreateSessionCompleteDelegate CreateSessionCompleteDelegate;
	/** 会话创建完成委托句柄 */
	FDelegateHandle CreateSessionCompleteHandle;

	/** 会话查找完成委托对象 */
	FOnFindSessionsCompleteDelegate FindSessionsCompleteDelegate;
	/** 会话查找完成委托句柄 */
	FDelegateHandle FindSessionsCompleteHandle;

	/** 会话加入完成委托对象 */
	FOnJoinSessionCompleteDelegate JoinSessionCompleteDelegate;
	/** 会话加入完成委托句柄 */
	FDelegateHandle JoinSessionCompleteHandle;

	/** 会话销毁完成委托对象 */
	FOnDestroySessionCompleteDelegate DestroySessionCompleteDelegate;
	/** 会话销毁完成委托句柄 */
	FDelegateHandle DestroySessionCompleteHandle;

	/** 会话启动完成委托对象 */
	FOnStartSessionCompleteDelegate StartSessionCompleteDelegate;
	/** 会话启动完成委托句柄 */
	FDelegateHandle StartSessionCompleteHandle;
	
	bool bCreateSessionOnDestroy = false;
	int32 LastNumPublicConnections;
	FString LastMatchType;
};
