// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OnlineSubsystemTypes.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "OnlineSessionSettings.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Menu.generated.h"

class UMultiplayerSessionsSubsystem;

/**
 * UMenu
 *
 * 联机大厅菜单控件，继承自 UUserWidget。
 * 提供"创建房间"和"加入房间"两个核心功能入口。
 * 通过 UMultiplayerSessionsSubsystem 与底层联机会话系统交互，
 * 监听会话创建、查找、加入、销毁等事件并做出 UI 响应。
 *
 * 使用方式：
 *   1. 在蓝图中创建此控件的子类
 *   2. 将两个 UButton（HostButton / JoinButton）绑定到对应控件
 *   3. 调用 MenuSetup() 初始化并显示菜单
 */
UCLASS()
class MULTIPLAYERSESSIONS_API UMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	/**
	 * 初始化菜单并显示。
	 * 将菜单添加到视口，设置输入模式为仅 UI，
	 * 获取 MultiplayerSessionsSubsystem 并绑定其回调委托。
	 *
	 * @param NumOfPublicConnections 公共连接数（默认为 4）
	 * @param TypeOfMatch 比赛类型标识字符串（默认为 "Battle_yuyi"）
	 */
	UFUNCTION(BlueprintCallable)
	void MenuSetup(int32 NumOfPublicConnections = 4, FString TypeOfMatch = FString(TEXT("Battle_yuyi")), FString LobbyPath = FString(TEXT("/Game/Map/Lobby")));

protected:
	/**
	 * 控件初始化。
	 * 绑定 HostButton 和 JoinButton 的点击事件。
	 *
	 * @return 初始化成功返回 true
	 */
	virtual bool Initialize() override;

	/**
	 * 控件析构前回调。
	 * 清理菜单状态并调用父类 NativeDestruct。
	 */
	virtual void NativeDestruct() override;

	// --- 会话事件回调（由 Subsystem 触发） ---

	/**
	 * 会话创建完成回调。
	 * 成功时跳转到大厅地图；失败时输出错误信息。
	 *
	 * @param bWasSuccessful 是否成功创建会话
	 */
	UFUNCTION()
	void OnCreateSession(bool bWasSuccessful);

	/**
	 * 会话查找完成回调。
	 * 遍历搜索结果，找到匹配的 MatchType 后自动加入。
	 *
	 * @param SessionResults 查找到的会话结果列表
	 * @param bWasSuccessful  查找是否成功
	 */
	void OnFindSessions(const TArray<FOnlineSessionSearchResult>& SessionResults, bool bWasSuccessful);

	/**
	 * 会话加入完成回调。
	 * 获取目标会话地址并执行客户端旅行（ClientTravel）。
	 *
	 * @param Result 加入结果类型
	 */
	void OnJoinSession(EOnJoinSessionCompleteResult::Type Result);

	/**
	 * 会话销毁完成回调。
	 * 当前为空实现，可扩展用于界面重置等逻辑。
	 */
	UFUNCTION()
	void OnDestroySession(bool bWasSuccessful);

	/**
	 * 会话启动完成回调。
	 * 当前为空实现，可扩展用于游戏开始后的 UI 切换。
	 */
	UFUNCTION()
	void OnStartSession(bool bWasSuccessful);

private:
	/** "创建房间"按钮 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> HostButton;

	/** "加入房间"按钮 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> JoinButton;

	/**
	 * HostButton 点击处理。
	 * 调用 Subsystem 的 CreateSession 创建新会话。
	 */
	UFUNCTION()
	void HostButtonClicked();

	/**
	 * JoinButton 点击处理。
	 * 调用 Subsystem 的 FindSessions 搜索可用会话。
	 */
	UFUNCTION()
	void JoinButtonClicked();

	/**
	 * 菜单清理。
	 * 从父控件移除自身，恢复游戏输入模式并隐藏鼠标光标。
	 */
	void MenuTearDown();

	/** 多人联机会话子系统的引用 */
	TObjectPtr<UMultiplayerSessionsSubsystem> MultiplayerSessionsSubsystem;

	/** 公共连接数（默认 4） */
	int32 NumPublicConnections{4};

	/** 匹配类型标识（默认 "Battle_yuyi"） */
	FString MatchType{TEXT("Battle_yuyi")};
	
	FString PathToLobby{TEXT("/Game/Maps/Lobby?listen")};
};
