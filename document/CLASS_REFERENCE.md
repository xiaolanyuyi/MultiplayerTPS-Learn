# Blaster 类参考（Class Reference）

> 按目录分组记录 `Source/Blaster` 中每个类的作用、关键成员与职责边界。随代码演进更新。

## 目录

- [Character/（角色与动画）](#character角色与动画)
- [Components/（战斗组件）](#components战斗组件)
- [Weapon/（武器与投射物）](#weapon武器与投射物)
- [HUD/（HUD 与头顶 Widget）](#hudhud-与头顶-widget)
- [PlayerController/（玩家控制器）](#playercontroller玩家控制器)
- [GameMode/（游戏模式）](#gamemode游戏模式)
- [Interfaces/（接口）](#interfaces接口)
- [BlasterTypes/（共享类型）](#blastertypes共享类型)

## Character/（角色与动画）

### ABlasterCharacter
`Character/BlasterCharacter.*`

玩家角色本体（`ACharacter` 子类，蓝图基类 `BP_BlasterCharacter`）。

- **组件**：`CameraBoom`（SpringArm，TargetArmLength=600，跟随控制旋转）、`FollowCamera`、`OverheadWidget`（头顶角色名/NetRole）、`CombatComponent`（replicated）
- **碰撞**：胶囊体/网格忽略 `ECC_Camera`；网格 Block `ECC_Visibility`（准星/射击射线可命中）
- **移动**：`bOrientRotationToMovement`、蹲伏开启、`NetUpdateFrequency=66 / Min=33`
- **复制**：`OverlappingWeapon`（COND_OwnerOnly + OnRep 控制拾取提示）
- **动画数据源**：AimOffset（AO_Yaw/AO_Pitch）、TurnInPlace（TuringInPlace/InterpAO_Yaw）、FABRIK 所需 `GetHitTarget()`/`GetFollowCamera()`
- **战斗入口**：输入（Move/Look/Jump/Equip/Crouch/Aim/Fire）→ 转发到 CombatComponent；`PlayFireMontage`；`ReceiveDamage`（扣血钳制）
- **P6.9**：`HideCameraIfCharacterClose`（相机距角色 < `CameraThreshold=200` 时隐藏网格 + 武器 `bOwnerNoSee`，仅本地控制端，Tick 每帧调用）
- **接口**：实现 `IInteractWithCrosshairsInterface`

### UBlasterAnimInstance
`Character/BlasterAnimInstance.*`

角色动画实例（供 ABP_BlasterAnim 消费）。`NativeUpdateAnimation` 每帧从角色/移动组件采集数据：

- **移动**：GroundSpeed、bIsInAir、VerticalVelocity、bIsAccelerating、bIsCrouching
- **姿态**：bWeaponEquipped、bAiming、YawOffset（朝向偏移，RInterpTo 平滑）
- **瞄准偏移**：AO_Yaw、AO_Pitch（来自角色 AimOffset）
- **IK/持枪**：`LeftHandTransform`（武器 LeftHandSocket 世界变换 → 手骨空间，供 FABRIK）；`RightHandTransform` + `RightHandRotation`（本地端：根骨骼位置 LookAt 准星命中点，RInterpTo 40 插值）；`bLocallyControlled`

## Components/（战斗组件）

### UCombatComponent
`Components/CombatComponent.*`

战斗组件（replicated，`SetIsReplicated(true)`），角色战斗逻辑核心。指针 `Character` 在 `PostInitializeComponents` 中由角色注入。

- **装备**：`EquipWeapon`（设置 EWS_Equipped、RightHandSocket 挂载、SetOwner、切换移动旋转模式）；`EquippedWeapon` 复制 + OnRep 客户端补挂
- **瞄准**：`bAiming` 复制 + `ServerSetAiming` RPC；BaseWalkSpeed(800)/AimWalkSpeed(600) 切换
- **开火**：`FireButtonPressed`（置 `CrosshairShootingFactor=0.75` → TraceUnderCrosshairs → `ServerFire(命中点)` → `MulticastFire`，命中点 `FVector_NetQuantize` 传输）；武器 Fire 播放蒙太奇/枪口动画
- **准星射线**：`TraceUnderCrosshairs`（屏幕中心反投影，起点跳过自身角色+25，`ECC_Visibility` 通道，**忽略自身角色** `FCollisionQueryParams::AddIgnoredActor`；未命中时取 1200 单位空中点）；每帧更新 `HitTarget`
- **HUD**：`SetHUDCrosshairs`（从武器复制五向贴图；速度/空中/瞄准/射击四因子合成 `CrosshairsSpread`；颜色固定白色——命中变红逻辑已注释）
- **瞄准缩放**：`InterpFOV`（瞄准 → 武器 `ZoomedFOV`，松开 → `DefaultFOV`，插值速度分别来自武器/组件）
- **复制**：`EquippedWeapon`、`bAiming`

## Weapon/（武器与投射物）

### AWeapon
`Weapon/Weapon.*`

武器基类（`AActor`，蓝图基类 `BP_AssaultRifle`）。

- **组件**：`WeaponMesh`（骨骼网格）、`AreaSphere`（服务端拾取 Overlap）、`PickupWidget`（拾取提示）
- **状态**：`EWeaponState`（Initial/Equipped/Dropped）复制 + OnRep（Equipped 时隐藏提示/关闭碰撞）
- **准星数据**：5 个 Crosshair 贴图（public，供 CombatComponent 取用）
- **瞄准缩放参数**：`ZoomedFOV=30`、`ZoomInterpSpeed=20`
- **开火**：`Fire(HitTarget)` 播放 `FireAnimation`（枪口动画）并从 AmmoEject Socket 生成 `CasingClass` 弹壳
- **注意**：武器网格 `ECC_Visibility` 命中依赖角色网格的 Block 设置

### AProjectileWeapon
`Weapon/ProjectileWeapon.*`

投射物武器（`AWeapon` 子类）。`Fire` 时从 MuzzleFlash Socket 生成 `ProjectileClass` 投射物，方向指向命中点（仅服务端执行）。

### AProjectile
`Weapon/Projectile.*`

投射物基类（replicated）。

- **组件**：`CollisionBox`（Box 碰撞，Ignore 除 Visibility/WorldStatic 外通道）、`ProjectileMovementComponent`（初速 15000，旋转跟随速度）、`TracerComponent`（拖尾粒子）
- **命中**：服务端 `OnHit` 销毁；`Destroyed()` 播放命中粒子/音效
- **伤害参数**：`Damage=20`、`HeadShotDamage=40`（暴露给子类/蓝图）
- **注意**：`Tick` 被重写（当前实现为空）

### AProjectileBullet
`Weapon/ProjectileBullet.*`

子弹投射物（`AProjectile` 子类）。命中 `head` 骨骼时爆头伤害翻倍，`ApplyDamage` 结算伤害。

### ACasing
`Weapon/Casing.*`

弹壳（模拟物理）：生成时施加 Eject 冲量、碰撞地面播放音效、落地后 `SetLifeSpan` 延迟销毁；静态数组 `AliveCasings` 限制场上最多 `MaxShells=50`，超出销毁最旧。

## HUD/（HUD 与头顶 Widget）

### ACFDCHUD
`HUD/CFDCHUD.*`

HUD 类（`AHUD` 子类，蓝图基类 `BP_HUD`）。

- **FHUDPackage**：准星数据包结构（五向贴图 + `CrosshairsSpread` 扩散量 + `CrosshairsColor` 颜色）
- **DrawHUD**：居中绘制五向准星（`CrosshairSpreadMax=16` 缩放扩散；屏幕 Y 轴向下：上准星负偏移、下准星正偏移）
- **接口**：`SetHUDPackage`（每帧由 CombatComponent 推送）

### UOverheadWidget
`HUD/OverheadWidget.*`

头顶 Widget（`UUserWidget` 子类）：显示角色名与 Local/Remote Net Role（调试用）。角色 BeginPlay 时通过 `SetOwnerPlayer` 绑定。

## PlayerController/（玩家控制器）

### ABlasterPlayerController
`PlayerController/BlasterPlayerController.*`

玩家控制器（空壳，蓝图基类 `BP_BlasterController`）。`SetHUDCrosshairs` 中缓存此引用（Cast 一次）；后续计划用于时间同步/分数等。

## GameMode/（游戏模式）

### ALobbyGameMode
`GameMode/LobbyGameMode.*`

大厅 GameMode（蓝图基类 `GM_LobbyGameMode`）：`PostLogin` 时玩家数 ≥ 2 → `ServerTravel` 到 `/Game/Map/BlasterMap?listen`。

### ABlasterGameMode
`GameMode/BlasterGameMode.*`

游戏主 GameMode（空壳，蓝图基类 `GM_BlasterGameMode`），暂无自定义逻辑。

## Interfaces/（接口）

### IInteractWithCrosshairsInterface
`Interfaces/InteractWithCrosshairsInterface.*`

空接口（`UINTERFACE(MinimalAPI)`），`ABlasterCharacter` 实现。原用于准星命中变红判断（`Implements<T>()`），当前逻辑已注释、未使用；接口保留供后续复用。

## BlasterTypes/（共享类型）

### ETuringInPlace
`BlasterTypes/TuringInPlace.h`

原地转体状态枚举：`ETIP_Left`（左转）/ `ETIP_Right`（右转）/ `ETIP_NotTurning`（未转体）。由角色 TurnInPlace 维护、动画蓝图消费。

## 附：构建/日志

- 构建：`& "E:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" BlasterEditor Win64 Development -Project="E:\01UE project\Blaster\Blaster.uproject" -WaitMutex`
- 日志：`Saved\Logs\Blaster.log`
