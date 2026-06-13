// Fill out your copyright notice in the Description page of Project Settings.


#include "Menu.h"
#include "MultiplayerSessionsSubsystem.h"
#include "GameFramework/GameSession.h"

/**
 * 初始化菜单并将其显示在屏幕上。
 *
 * 执行流程：
 *   1. 将控件添加到视口并设置为可见、可聚焦
 *   2. 设置输入模式为仅 UI，显示鼠标光标
 *   3. 获取 GameInstance 中的 UMultiplayerSessionsSubsystem
 *   4. 绑定 Subsystem 的五个会话事件委托
 *
 * @param NumOfPublicConnections 公共连接数
 * @param TypeOfMatch 比赛类型标识字符串
 */
void UMenu::MenuSetup(int32 NumOfPublicConnections, FString TypeOfMatch, FString LobbyPath)
{
	PathToLobby = FString::Printf(TEXT("%s?listen"), *LobbyPath);
	NumPublicConnections = NumOfPublicConnections;
	MatchType = TypeOfMatch;

	AddToViewport();
	SetVisibility(ESlateVisibility::Visible);
	SetIsFocusable(true);

	TObjectPtr<UWorld> World = GetWorld();
	if (World)
	{
		TObjectPtr<APlayerController> PlayerController = World->GetFirstPlayerController();
		if (PlayerController)
		{
			FInputModeUIOnly InputModeData;
			InputModeData.SetWidgetToFocus(TakeWidget());
			InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PlayerController->SetInputMode(InputModeData);
			PlayerController->SetShowMouseCursor(true);
		}
	}

	TObjectPtr<UGameInstance> GameInstance = GetGameInstance();
	if (GameInstance)
	{
		MultiplayerSessionsSubsystem = GameInstance->GetSubsystem<UMultiplayerSessionsSubsystem>();
	}

	if (MultiplayerSessionsSubsystem)
	{
		MultiplayerSessionsSubsystem->MultiplayerOnCreateSessionComplete.AddDynamic(this, &ThisClass::OnCreateSession);
		MultiplayerSessionsSubsystem->MultiplayerOnFindSessionsComplete.AddUObject(this, &ThisClass::OnFindSessions);
		MultiplayerSessionsSubsystem->MultiplayerOnJoinSessionComplete.AddUObject(this, &ThisClass::OnJoinSession);
		MultiplayerSessionsSubsystem->MultiplayerOnDestroySessionComplete.AddDynamic(this, &ThisClass::OnDestroySession);
		MultiplayerSessionsSubsystem->MultiplayerOnStartSessionComplete.AddDynamic(this, &ThisClass::OnStartSession);
	}
}

/**
 * 控件初始化（UE 控件系统调用）。
 *
 * 绑定 HostButton 和 JoinButton 的点击事件到对应的处理函数。
 *
 * @return 初始化成功返回 true
 */
bool UMenu::Initialize()
{
	if (!Super::Initialize())
	{
		return false;
	}
	if (HostButton)
	{
		HostButton->OnClicked.AddDynamic(this, &ThisClass::HostButtonClicked);
	}
	if (JoinButton)
	{
		JoinButton->OnClicked.AddDynamic(this, &ThisClass::JoinButtonClicked);
	}
	return true;
}

/**
 * 控件析构前回调。
 * 在控件被销毁前清理菜单状态。
 */
void UMenu::NativeDestruct()
{
	MenuTearDown();
	Super::NativeDestruct();
}

/**
 * 托管人创建会话成功后的回调。
 *
 * 行为：
 *   - 成功：在屏幕上显示成功信息，并服务器旅行到大厅地图
 *   - 失败：在屏幕上显示失败信息
 *
 * @param bWasSuccessful 会话是否创建成功
 */
void UMenu::OnCreateSession(bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1,
				5.0f,
				FColor::Blue,
				FString::Printf(TEXT("Session Created Successfully"))
					);
		}

		TObjectPtr<UWorld> World = GetWorld();
        if (World)
        {
        	World->ServerTravel(PathToLobby);
        }
	} else
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1,
				5.0f,
				FColor::Red,
				FString::Printf(TEXT("Failed to Create Session"))
					);
		}
		HostButton->SetIsEnabled(true);
	}


}

/**
 * 找到会话后的回调。
 *
 * 遍历搜索结果，找到 MatchType 匹配的会话后自动加入。
 * 如果找到匹配项，设置 Lobbies 和 Presence 标志后调用 JoinSession。
 *
 * @param SessionResults 搜索到的会话结果列表
 * @param bWasSuccessful  搜索是否成功
 */
void UMenu::OnFindSessions(const TArray<FOnlineSessionSearchResult>& SessionResults, bool bWasSuccessful)
{
	if (MultiplayerSessionsSubsystem==nullptr)
    {
    	return;
    }
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f,
			FColor::Yellow,
			FString::Printf(TEXT("Found %d Results"), SessionResults.Num())
			);
	}

	for (auto Result : SessionResults)
	{
		FString SettingsValue;
		Result.Session.SessionSettings.Get(FName("MatchType"), SettingsValue);
		if (SettingsValue == MatchType)
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(0, 2.f, FColor::Green, TEXT("Find Session Results"));
			}
			Result.Session.SessionSettings.bUseLobbiesIfAvailable = true;
			Result.Session.SessionSettings.bUsesPresence = true;
			MultiplayerSessionsSubsystem->JoinSession(Result);
			return;
		}
	}
	
	if (!bWasSuccessful || SessionResults.Num() == 0)
	{
		JoinButton->SetIsEnabled(true);
	}
}

/**
 * 加入会话完成后的回调。
 *
 * 加入成功后获取会话连接地址并执行客户端旅行（ClientTravel）。
 * 失败时在屏幕上显示错误原因。
 * 包含详细的空指针检查和调试信息输出。
 *
 * @param Result 加入操作的结果类型
 */
void UMenu::OnJoinSession(EOnJoinSessionCompleteResult::Type Result)
{
	// 处理加入失败的情况
	if (Result != EOnJoinSessionCompleteResult::Success)
	{
		if (GEngine)
		{
			FString ErrorMsg = FString::Printf(TEXT("Join failed! Reason: %d"), static_cast<int32>(Result));
			GEngine->AddOnScreenDebugMessage(-1,
				5.0f,
				FColor::Red,
				ErrorMsg
				);
		}
	} 
	else
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1,
				5.0f,
				FColor::Green,
				FString::Printf(TEXT("Join Session Success"))
				);
		}
	}

	// --- 第 1 层：获取 OnlineSubsystem 并验证 ---
	IOnlineSubsystem* Subsystem = IOnlineSubsystem::Get();
	
	if (Subsystem)
	{
		// --- 第 2 层：获取 SessionInterface 并验证 ---
		IOnlineSessionPtr SessionInterface = Subsystem->GetSessionInterface();
		if (SessionInterface.IsValid())
		{
			// 从已加入的会话中解析出连接地址（IP:Port）
			FString Address;
			SessionInterface->GetResolvedConnectString(NAME_GameSession, Address);

			// --- 第 3 层：获取 PlayerController 并验证 ---
			APlayerController* PlayerController = GetGameInstance()->GetFirstLocalPlayerController();
			if (PlayerController)
			{
				// 一切就绪：客户端旅行到目标会话服务器
				PlayerController->ClientTravel(Address, ETravelType::TRAVEL_Absolute);
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Green, TEXT("Traveling to session..."));
				}
				// 补充检查：地址是否为空（防止 ClientTravel 失效）
				if (Address == "")
				{
					if (GEngine)
					{
						GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("Address is empty! Cannot travel to session."));
					}
				}
				else {
					// 地址有效，打印目标地址便于调试
					if (GEngine)
					{
						GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Green, FString::Printf(TEXT("Traveling to session at address: %s"), *Address));
					}
				}
			} else
			{
				// PlayerController 为空，无法执行 ClientTravel
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("PlayerController is null! Cannot travel to session."));
				}
			}

		}
		else
		{
			// SessionInterface 无效，无法获取连接字符串
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("SessionInterface is invalid! Cannot get connect string."));
			}
		}
	} 
	else
	{
		// OnlineSubsystem 为空（可能未配置或未初始化），无法获取 SessionInterface
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("OnlineSubsystem is null! Cannot get session interface."));
		}
	}
	
	if (Result != EOnJoinSessionCompleteResult::Success)
	{
		JoinButton->SetIsEnabled(true);
	}

}

/**
 * 会话销毁完成回调。
 * 当前为空实现，可扩展用于 UI 重置等逻辑。
 *
 * @param bWasSuccessful 会话是否成功销毁
 */
void UMenu::OnDestroySession(bool bWasSuccessful)
{
}

/**
 * 会话启动完成回调。
 * 当前为空实现，可扩展用于游戏开始后的界面切换。
 *
 * @param bWasSuccessful 会话是否成功启动
 */
void UMenu::OnStartSession(bool bWasSuccessful)
{
}

/**
 * "创建房间"按钮点击处理。
 * 通过 Subsystem 创建带有当前设置的新会话。
 */
void UMenu::HostButtonClicked()
{
	HostButton->SetIsEnabled(false);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(0, 2.f, FColor::Red, TEXT("Host Button Pressed"));
	}
	if (MultiplayerSessionsSubsystem)
	{
		MultiplayerSessionsSubsystem->CreateSession(NumPublicConnections, MatchType);
	}
}

/**
 * "加入房间"按钮点击处理。
 * 通过 Subsystem 搜索可用会话（最大 10000 条结果）。
 */
void UMenu::JoinButtonClicked()
{
	JoinButton->SetIsEnabled(false);
	if (MultiplayerSessionsSubsystem)
	{
		MultiplayerSessionsSubsystem->FindSessions(10000);
	}
}

/**
 * 菜单清理。
 *
 * 将控件从父容器移除，恢复游戏输入模式并隐藏鼠标光标。
 * 在控件销毁或显式关闭菜单时调用。
 */
void UMenu::MenuTearDown()
{
	RemoveFromParent();
	TObjectPtr<UWorld> World = GetWorld();
	if (World)
	{
		TObjectPtr<APlayerController> PlayerController = World->GetFirstPlayerController();
		if (PlayerController)
		{
			FInputModeGameOnly InputModeData;
			PlayerController->SetInputMode(InputModeData);
			PlayerController->SetShowMouseCursor(false);
		}
	}
}
