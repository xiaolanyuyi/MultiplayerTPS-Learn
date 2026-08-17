# Blaster 项目结构说明

> 本文档用于帮助 AI / 开发者快速了解项目全貌：模块划分、类职责、联机架构与已知坑点。

## 1. 项目概览

| 项目 | 值 |
|---|---|
| 引擎 | Unreal Engine 5.5.4（`E:\Program Files\Epic Games\UE_5.5`） |
| 项目类型 | 第三人称射击（TPS）多人联机游戏 |
| 联机方案 | Steam Online Subsystem（`SteamDevAppId=480`，Spacewar 测试 AppID） |
| 生成工具 | Visual Studio 2022（`E:\IDE\Microsoft Visual Studio\18`） |
| 工程文件 | `Blaster.uproject`（`FileVersion: 3`，Modules: Blaster，Plugins: MultiplayerSessions） |

## 2. 顶层目录结构

```
Blaster/
├── Config/                          # 配置文件（DefaultEngine.ini 含联机配置）
├── Content/                         # 资源（地图、蓝图、角色资产等）
│   ├── Map/                         # 地图：Starter(默认)、Lobby、BlasterMap、TestMap、TransitionMap
│   ├── BluePrints/                  # 蓝图：BP_BlasterCharacter、GM_LobbyGameMode、GM_BlasterGameMode 等
│   ├── Input/                       # Enhanced Input 动作/映射
│   └── ...                          # 角色/武器/场景资产包（Lyra 动画资源、音效、FX）
├── Plugins/
│   └── MultiplayerSessions/         # 自定义联机会话插件（核心）
├── Source/
│   └── Blaster/                     # 游戏主模块
│       ├── BlasterTypes/            # 共享类型（ETuringInPlace 等）
│       ├── GameMode/                # LobbyGameMode、BlasterGameMode
│       ├── Character/               # BlasterCharacter、BlasterAnimInstance
│       ├── Components/              # CombatComponent
│       ├── Interfaces/              # InteractWithCrosshairsInterface（空接口）
│       ├── Weapon/                  # Weapon、ProjectileWeapon、Projectile、ProjectileBullet、Casing
│       ├── HUD/                     # CFDCHUD、OverheadWidget
│       ├── PlayerController/        # BlasterPlayerController
│       ├── Blaster.h / Blaster.cpp  # 模块入口
│       └── Blaster.Build.cs
├── Binaries/ Intermediate/ Saved/   # 构建产物与日志（Saved/Logs/Blaster.log 为日志位置）
└── Blaster.uproject
```

## 3. 游戏模块 `Source/Blaster`

依赖：`Core`、`CoreUObject`、`Engine`、`InputCore`、`EnhancedInput`、`Niagara`、`OnlineSubsystem`、`OnlineSubsystemSteam`、`MultiplayerSessions`、`UMG`（私有：`Slate`、`SlateCore`）

| 类 | 文件 | 职责 |
|---|---|---|
| `ABlasterGameMode` | `GameMode/BlasterGameMode.*` | 空壳 GameMode，无自定义逻辑（蓝图子类为 GM_BlasterGameMode） |
| `ALobbyGameMode` | `GameMode/LobbyGameMode.*` | 大厅 GameMode：`PostLogin` 时若玩家数 ≥ 2，无缝旅行（`ServerTravel`）到 `/Game/Map/BlasterMap?listen`；蓝图子类 GM_LobbyGameMode |
| `ABlasterCharacter` | `Character/BlasterCharacter.*` | 玩家角色：SpringArm + FollowCamera，Enhanced Input（Move/Look/Jump/Equip/Crouch/Aim/Fire），`UCombatComponent`、头顶 `OverheadWidget`；复制 `OverlappingWeapon`；AimOffset / TurnInPlace / FABRIK 数据源；Health/MaxHealth（`ReceiveDamage` 接 `OnTakeAnyDamage`）；`GetHitTarget()`/`GetFollowCamera()`；实现 `IInteractWithCrosshairsInterface`；网格 `ECC_Camera=Ignore`、`ECC_Visibility=Block`（保证准星射线可命中）；相机贴近时隐藏角色（`HideCameraIfCharacterClose`，`CameraThreshold=200`）；`NetUpdateFrequency=66`；蓝图子类 BP_BlasterCharacter |
| `UBlasterAnimInstance` | `Character/BlasterAnimInstance.*` | 动画实例：暴露 GroundSpeed、bIsInAir、VerticalVelocity、bIsAccelerating、bWeaponEquipped、bIsCrouching、bAiming、YawOffset、AO_Yaw/AO_Pitch、LeftHandTransform、TuringInPlace、RightHandTransform、RightHandRotation、bLocallyControlled 供动画蓝图使用（ABP_BlasterAnim） |
| `UCombatComponent` | `Components/CombatComponent.*` | 战斗组件（replicated）：装备武器（RightHandSocket 挂载）、瞄准（`bAiming` + `ServerSetAiming` RPC）、开火（`ServerFire` → `MulticastFire`，命中点 `FVector_NetQuantize` 传输）、准星射线 `TraceUnderCrosshairs`（每帧更新 `HitTarget`；`FCollisionQueryParams::AddIgnoredActor` 忽略自身角色，避免抬头命中自己）、`SetHUDCrosshairs`（准星贴图 + 速度/空中/瞄准/射击四因子扩散；颜色固定白色，"命中角色变红"逻辑已注释）、瞄准缩放 `InterpFOV`（`DefaultFOV`↔武器 `ZoomedFOV` 插值）、Base/AimWalkSpeed |
| `ACFDCHUD` | `HUD/CFDCHUD.*` | HUD（蓝图子类 BP_HUD）：`FHUDPackage` 准星数据包（五向贴图 + spread + 颜色），`DrawHUD` 居中绘制准星（CrosshairSpreadMax 缩放扩散，屏幕 Y 轴向下：上准星负偏移、下准星正偏移） |
| `ABlasterPlayerController` | `PlayerController/BlasterPlayerController.*` | 玩家控制器（空壳，蓝图子类 BP_BlasterController）；后续用于时间同步/分数等 |
| `AWeapon` | `Weapon/Weapon.*` | 武器基类：WeaponMesh、AreaSphere（拾取 Overlap）、PickupWidget、复制 `WeaponState`、`Fire()` 播放枪口动画并从 AmmoEject Socket 生成弹壳；Crosshair 贴图 ×5（public）、`ZoomedFOV`/`ZoomInterpSpeed`（瞄准缩放参数） |
| `AProjectileWeapon` | `Weapon/ProjectileWeapon.*` | 投射物武器：`Fire` 时从 MuzzleFlash Socket 生成 `ProjectileClass`（仅服务端） |
| `AProjectile` | `Weapon/Projectile.*` | 投射物基类（replicated）：CollisionBox、ProjectileMovementComponent、Tracer 拖尾、命中粒子/音效、`Destroyed()` 清理；服务端 `OnHit` |
| `AProjectileBullet` | `Weapon/ProjectileBullet.*` | 子弹投射物：命中 `head` 骨骼时爆头伤害翻倍，`ApplyDamage` 结算 |
| `ACasing` | `Weapon/Casing.*` | 弹壳（模拟物理）：Eject 冲量、碰撞音效、寿命销毁；静态数组限制场上弹壳上限（MaxShells=50） |
| `UOverheadWidget` | `HUD/OverheadWidget.*` | 头顶 Widget：显示 Local/Remote Net Role（调试用） |
| `IInteractWithCrosshairsInterface` | `Interfaces/InteractWithCrosshairsInterface.*` | 空接口（`UINTERFACE(MinimalAPI)`），`ABlasterCharacter` 实现；供准星射线判断"命中对象是否可交互"用（当前命中变红逻辑已注释，未使用） |
| `ETuringInPlace` | `BlasterTypes/TuringInPlace.h` | 原地转体状态枚举（Left/Right/NotTurning） |

## 4. 联机插件 `Plugins/MultiplayerSessions`

模块依赖：`Core`、`OnlineSubsystem`、`OnlineSubsystemSteam`、`UMG`（私有：`CoreUObject`、`Engine`、`Slate`、`SlateCore`）

```
MultiplayerSessions/
├── MultiplayerSessions.uplugin       # Runtime 模块，依赖 OnlineSubsystem / OnlineSubsystemSteam
└── Source/MultiplayerSessions/
    ├── Public/
    │   ├── MultiplayerSessionsSubsystem.h   # UGameInstanceSubsystem 子类
    │   └── Menu.h                            # UMenu : UUserWidget
    └── Private/
        ├── MultiplayerSessionsSubsystem.cpp
        └── Menu.cpp
```

### 4.1 `UMultiplayerSessionsSubsystem`（核心类）

`UGameInstanceSubsystem`，封装 Online Session Interface 完整生命周期，把引擎原生回调转成自定义委托供 UI 层绑定。

- **公开接口**：`CreateSession(NumPublicConnections, MatchType)`、`FindSessions(MaxSearchResults, MatchType = "")`、`JoinSession(SessionResult)`、`DestroySession()`、`StartSession()`
- **自定义委托**：
  - `FMultiplayerOnCreateSessionComplete`（Dynamic，蓝图可绑）
  - `FMultiplayerOnFindSessionsComplete`（C++ 多播，含结果数组）
  - `FMultiplayerOnJoinSessionComplete`（C++ 多播，参数为 `EOnJoinSessionCompleteResult::Type`）
  - `FMultiplayerOnDestroySessionComplete` / `FMultiplayerOnStartSessionComplete`（Dynamic）
- **内部状态**：`SessionInterface`、`LastSessionSettings`、`LastSessionSearch`（TSharedPtr 防 GC）、各原生委托句柄、`bCreateSessionOnDestroy`（同名会话先销毁再创建）
- **创建会话要点**（`CreateSession`）：
  - `bIsLANMatch` = 子系统为 `NULL` 时为 true，否则 false
  - `bUsesPresence = true`、`bUseLobbiesIfAvailable = true`（Steam 走 Lobby 流程的必需组合）
  - `bShouldAdvertise = true`、`bAllowJoinInProgress = true`、`bAllowJoinViaPresence = true`
  - 设置自定义键 `MatchType`（`ViaOnlineServiceAndPing`），供搜索过滤
  - `BuildUniqueId = 1`（Steam 下会被引擎覆盖为 `GetBuildUniqueId()`，即构建版本哈希）
- **搜索要点**（`FindSessions`）：`MaxSearchResults`、`SEARCH_LOBBIES` 查询、可选 `MatchType` 字符串过滤（引擎会转成 Steam `AddRequestLobbyListStringFilter`，避免其他使用同一 AppId 的游戏 lobby 污染结果）

### 4.2 `UMenu`（UI 层）

`UUserWidget` 子类，含 `HostButton` / `JoinButton`（BindWidget）。

- `MenuSetup(NumOfPublicConnections = 4, TypeOfMatch = "Battle_yuyi", LobbyPath = "/Game/Map/Lobby")`：初始化并绑定子系统 5 个委托
- **Host 流程**：`HostButtonClicked` → `CreateSession` → 成功回调中 `World->ServerTravel(PathToLobby)`（PathToLobby 自动追加 `?listen`）
- **Join 流程**：`JoinButtonClicked` → `FindSessions(100, MatchType)` → `OnFindSessions` 遍历结果匹配 `MatchType` 后调用 `JoinSession` → 成功回调中 `GetResolvedConnectString` + `PlayerController->ClientTravel`
- 失败时恢复按钮可用状态并屏幕输出错误

## 5. 联机架构与流程

### 5.1 配置（`Config/DefaultEngine.ini`）

```ini
[/Script/Engine.Engine]
+NetDriverDefinitions=(DefName="GameNetDriver",DriverClassName="OnlineSubsystemSteam.SteamNetDriver",DriverClassNameFallback="OnlineSubsystemUtils.IpNetDriver")

[OnlineSubsystem]
DefaultPlatformService=Steam

[OnlineSubsystemSteam]
bEnabled=true
SteamDevAppId=480          ; Spacewar 测试 AppID（与其他开发项目共用，搜索会被污染）
bInitServerOnClient=true   ; 客户端也初始化 Game Server API（listen server 必需）

[/Script/OnlineSubsystemSteam.SteamNetDriver]
NetConnectionClassName="OnlineSubsystemSteam.SteamNetConnection"
```

### 5.2 会话生命周期

```
Host:  CreateSession(4, "Battle_yuyi")
        → Steam 创建 Lobby（bUsesPresence=true 决定 lobby 类型）
        → 回调成功 → ServerTravel 到 Lobby?listen
        → LobbyGameMode.PostLogin：玩家数 ≥ 2 后 ServerTravel 到 BlasterMap?listen

Client: FindSessions(100, "Battle_yuyi")   → 引擎转 Steam RequestLobbyList + MatchType 字符串过滤
        → 解析结果（需 build id 一致 + 关键键齐全）
        → JoinSession(Result)              → Steam JoinLobby
        → 回调成功 → GetResolvedConnectString → ClientTravel 到主机
```

## 6. 已知问题与坑点（重要）

1. **UE 5.5 Steam JoinSession 返回 reason 5（UnknownError）**：`FOnlineSessionSteam::JoinSession`（引擎 `OnlineSessionInterfaceSteam.cpp:856`）要求 `bUsesPresence == bUseLobbiesIfAvailable`，但 Steam 不会把 `bUseLobbiesIfAvailable` 序列化进 lobby 数据，客户端解析搜索结果时它恒为 `false`（`bUsesPresence` 从 SessionFlags 恢复为 `true`）→ 必然不匹配 → 直接失败，**Steam JoinLobby 根本不会被调用**。
   **已修复**：`OnFindSessionsComplete` 广播前对每个结果归一化 `bUseLobbiesIfAvailable = bUsesPresence`。若再出现此问题，检查该修复是否在客户端生效。
2. **AppId 480 搜索污染**：Spacewar 被全球开发项目共用，一次搜索最多返回 50 个 lobby，绝大多数解析失败或被 build id 过滤。已通过 MatchType 过滤缓解；正式发布应申请独立 AppId。
3. **BuildUniqueId 过滤**：客户端只能找到 build id 完全一致的会话（`GetBuildUniqueId()` = 构建版本哈希），跨版本测试需重新打包两端。
4. **NULL 子系统测试**：`bIsLANMatch`/`bIsLanQuery` 在 NULL 子系统下为 true；NULL 为进程内存会话，无法跨机器测试。
5. **修复后需重新打包**：客户端与主机端必须使用同一版本的打包产物。
6. **武器 socket 命名**：`Assault_Rifle_A` 网格/骨架上的 socket 只有 `MuzzleFlash`、`AmmoEject`（骨架另有 `LeftHandSocket`，参考项目的 `Hand_R` 在此资产上不存在）。枪口对准逻辑用 `GetBoneTransform(0)`（根骨骼世界变换，恰好位于右手握把位置）替代参考的 `Hand_R` socket 查询；若换用其他武器资产需重新确认 socket 名与根骨骼位置。
7. **左手指向 socket 定义在骨架上**：`LeftHandSocket` 定义在 `Assault_Rifle_A_Skeleton`（骨架）而非网格资产上，调整位置需打开**骨架编辑器**（`Content/MilitaryWeapSilver/Weapons/Animations/Assault_Rifle_A_Skeleton`）；想在网格编辑器里调需在网格上新建同名覆盖 socket。
8. **UE5.5 已移除 `ECC_SkeletalMesh` 枚举**：参考代码 `GetMesh()->SetCollisionObjectType(ECC_SkeletalMesh)` 在 UE5.5 编译报 C2065（该枚举仅存在于 UE4）；移植时省略此句，仅保留 `SetCollisionResponseToChannel(ECC_Visibility, ECR_Block)` 即可保证准星/射击射线可命中角色网格。

## 7. 构建方式

```powershell
& "E:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" BlasterEditor Win64 Development -Project="E:\01UE project\Blaster\Blaster.uproject" -WaitMutex
```

日志位置：`Saved\Logs\Blaster.log`（打包版为 `Blaster\Saved\Logs\Blaster.log`）。联机问题排查可临时在 `DefaultEngine.ini` 追加 `[Core.Log] LogOnlineSession=Verbose`、`LogOnline=Verbose`，日志中搜索 `JoinLobby` / `Found X lobbies` / `Unable to parse search result` 定位。
