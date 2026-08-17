# Blaster 项目 Git 提交小结（按小节）

> 按课程小节（P4.x / P5.x）与开发阶段分组，总结每次提交做了什么。生成自 `git log`（master 分支 72 条提交）。

## 阶段零：项目初始化与联机插件（2026-07-13 ~ 08-03）

| 提交 | 小节 | 内容 |
|---|---|---|
| `847ebc6` | init | 创建 UE 5.5 项目骨架：`Blaster.uproject`、`Blaster.Build.cs`（含 Niagara/EnhancedInput/OnlineSubsystem 依赖）、默认 Config |
| `16d649d` | SessionPlugin | 创建 `Plugins/MultiplayerSessions` 插件：`UMultiplayerSessionsSubsystem`（GameInstanceSubsystem，封装 Create/Find/Join/Destroy/StartSession）+ `UMenu` 主菜单控件（WBP_Menu） |
| `05873e2` | Session plugin | 启用 Steam 联机：`DefaultPlatformService=Steam`、`SteamDevAppId=480`、SteamNetDriver 配置；新建 `Lobby` / `Starter` 地图并设为默认地图 |
| `fd1e082` | Asset Init | 导入 Lyra 角色动画资源（Idle/Walk/Jog/Crouch/Jump/Rifle/Pistol/Shotgun 等 FBX + uasset）、枪械音效与粒子 FX 资源包；GameMode 类初始化 |
| `0db3af7` | Init Character | 创建 `ABlasterCharacter` 空类；GameMode 重命名/迁移到 `GameMode/` 目录 |
| `83c700b` | Before Map Building | 角色基础移动：SpringArm + FollowCamera、Enhanced Input（Move/Look/Jump）；`UBlasterAnimInstance` 暴露 GroundSpeed/bIsInAir/bIsAccelerating；`ALobbyGameMode::PostLogin` 满 2 人 `ServerTravel` 到 BlasterMap |
| `78cb2b0` | normal change | Lobby 出发条件由 `== 2` 放宽为 `>= 2` |
| `3813643` | 联机插件试更新 | 插件健壮性：SessionInterface/World/LocalPlayer/UserId 空指针防护、`NativeDestruct` 解绑委托、搜索改用 `SEARCH_LOBBIES`、委托参数改名 |
| `c170bc7` | 联机插件设置 | `FindSessions` 增加可选 `MatchType` 过滤；**UE 5.5 Steam 修复**：`OnFindSessionsComplete` 中将 `bUseLobbiesIfAvailable` 归一化为 `bUsesPresence`，解决 JoinSession 返回 UnknownError(5) 的已知问题 |
| `d788656` | Map | 游戏地图搭建（资源） |
| `56321cb` | Finish Project Start | `UOverheadWidget`：角色头顶 Widget 显示 Local/Remote Net Role；Build.cs 增加 UMG/Slate 依赖 |

## P4 章节：装备系统与角色动画（2026-08-04 ~ 08-10）

### P4.1 ~ P4.3 武器与复制

| 提交 | 小节 | 内容 |
|---|---|---|
| `b784bd5` | Weapon Init | `AWeapon` 类：WeaponMesh + AreaSphere（服务端开启 Overlap）、`EWeaponState` 枚举（Initial/Equipped/Dropped） |
| `c0860bb` | Weapon pickup widget | 武器 `PickupWidget`，AreaSphere Begin/End Overlap 时显示/隐藏拾取提示 |
| `b5d2552` | P4.3 Variable Replication | `OverlappingWeapon` 复制（`COND_OwnerOnly` + `OnRep`），客户端由角色统一控制拾取提示显示 |
| `b48ec1d` / `f42cc95` / `497e4e2` | Show Widget logic fix | 拾取提示逻辑修复后又被 Revert（与 P4.4 一并回滚重做） |

### P4.4 ~ P4.6 装备武器

| 提交 | 小节 | 内容 |
|---|---|---|
| `e520aa8` → Revert → `59a79c7` | P4.4 Equipping Weapons | 新增 `UCombatComponent`（EquipWeapon：设置状态、`RightHandSocket` 挂载、SetOwner）；`EquipAction` 输入；首次仅服务端执行（`HasAuthority` 判断），随后 Revert 重做 |
| `3845ed9` | P4.5 RPC | `ServerEquipButtonPressed`（Server/Reliable RPC）；`WeaponState` 复制 + `OnRep_WeaponState` 客户端隐藏提示/关闭碰撞 |
| `d442b33` | P4.6 Equipped Animation Pose | `bWeaponEquipped` 动画变量；`EquippedWeapon` 复制到 CombatComponent（供动画蓝图判断持枪姿势） |

### P4.7 ~ P4.13 移动与瞄准

| 提交 | 小节 | 内容 |
|---|---|---|
| `36fb1eb` | P4.7 Crouch | 开启 `bCanCrouch`，`CrouchAction` 输入切换蹲/站，`bIsCrouching` 动画变量 |
| `bd9269c` | P4.8 Aiming | `AimAction`（Triggered/Completed），`bAiming` 复制 + `ServerSetAiming` RPC |
| `50279aa` | P4.9 RunningBlendSpace | 持枪跑步 BlendSpace 资源 |
| `6914b3c` | P4.10 Strafing | 计算 `YawOffset`（移动方向与瞄准方向偏航差，RInterpTo 平滑）；装备武器后 `bOrientRotationToMovement=false` + `bUseControllerRotationYaw=true`（同步到 OnRep） |
| `6ada15c` | P4.11 Idle and Jumps | `VerticalVelocity` 变量供跳跃/下落动画 |
| `6875788` | P4.12 Crouch Walking | 蹲走动画资源 |
| `7203cce` | P4.13 Aim Walking | `BaseWalkSpeed/AimWalkSpeed` 切换移动速度；角色胶囊体/网格忽略 Camera 通道 |
| `6a23c1f` / `af2c6e7` | 资源修复 | 动画资源优化、AimWalking 资源修复 |

### P4.14 ~ P4.20 瞄准偏移与转体

| 提交 | 小节 | 内容 |
|---|---|---|
| `529ea50` + `73aee55` | P4.14 Create AimOffsets | 创建瞄准偏移（Aim Offset）动画资源（含补充提交） |
| `4dba404` | P4.15 Applying Aim Offsets | `AimOffset()`：站立不动时累计 AO_Yaw，移动/空中时归零；AO_Pitch 跟随视角；每帧 Tick 调用 |
| `da82a43` | P4.16 Pitch in Multiplayer | 远程客户端 pitch 从 [270,360) 映射到 [-90,0)，解决联机俯仰角显示错误 |
| `f663200` | P4.17 Using Our Aim Offsets | 在动画蓝图中使用 AO 资源 |
| `b7431c3` | fix spell run | 目录重命名 `Charcter` → `Character`，清理 BOM/注释乱码 |
| `da6c108` | P4.18 FABRIK IK | 左手 IK：取武器 `LeftHandSocket` 世界变换 → 转到手骨空间，`LeftHandTransform` 供 FABRIK 节点抓握枪械 |
| `508fbd9` | p4.19 Turning in Place | `ETuringInPlace` 枚举（Left/Right/NotTurning）+ `TurnInPlace()`：AO_Yaw 超 ±90° 时触发转体 |
| `68479c2` | P4.20 Rotate Root Bone | `InterpAO_Yaw` 插值归零实现平滑转体，转体结束后重设 `StartingAimRotation` |

### P4.21 ~ P4.24 网络频率、蹲跳与音效

| 提交 | 小节 | 内容 |
|---|---|---|
| `9d484cf` / `dc484df` | P4.21 NetUpdate Frequency | `NetUpdateFrequency=66`、`MinNetUpdateFrequency=33`；`NetServerMaxTickRate=60` |
| `494d106` / `e7e7ad2` | P4.22 Crouch Unarmed | 蹲伏状态下按跳跃先站起再跳 |
| `cbfb73a` | P4.23 Rotating Running Animations | 跑步旋转动画资源（左/右斜跑） |
| `002ea46` | fix | 跑步动画 BlendSpace 资源修复 |
| `82fd177` | P4.24 Sound | 导入音效资源（衰减预设、武器开火/换弹等 Cue） |

## P5 章节：投射物与射击系统（2026-08-11 ~ 08-15）

| 提交 | 小节 | 内容 |
|---|---|---|
| `4933c2a` | P5.1 Projectile Weapon Class | `AProjectile`（BoxComponent 碰撞，Ignore 除 Visibility/WorldStatic 外通道）+ `AProjectileWeapon : AWeapon` 空类 |
| `4d88f20` | Fire Montage | `FireAction` 输入；`PlayFireMontage` 播放开火蒙太奇（Rifle Aim / hipfire 分段） |
| `bcbfd40` | Fire Weapon Effects | `AWeapon::Fire()` 播放枪口动画（FireAnimation） |
| `2fe9745` | P5.4 Fire Effects in Multiplayer | `ServerFire` + `MulticastFire`（Reliable）RPC 全端播放开火效果；`OnRep_EquippedWeapon` 客户端补挂武器 |
| `00d8934` | P5.5 The Hit Target | `TraceUnderCrosshairs()`：屏幕中心反投影射线，确定准星命中点（含调试红球） |
| `730ad1c` | P5.6 Spawning the Projectile | 命中点传入 `Fire(HitTarget)`；`ProjectileWeapon::Fire` 从 `MuzzleFlash` Socket 生成投射物（仅服务端） |
| `763579d` | include fix | 头文件包含修复 |
| `bf8602b` | P5.7 Projectile Movement Components | 添加 `UProjectileMovementComponent`（旋转跟随速度） |
| `ccabda1` | P5.8 Projectile Tracer | 投射物 `bReplicates=true`；BeginPlay 挂接 Tracer 拖尾粒子 |
| `86ef740` / `a7ff816` | P5.9 Replicating Hit Events | 开火流程改为：客户端 Trace → `ServerFire(命中点)` → `MulticastFire(命中点)`，命中点用 `FVector_NetQuantize` 传输；Trace 移出 Tick |
| `3b6f0c5` | P5.10 Projectile Hit Events | 服务端 `OnHit` 销毁投射物；`Destroyed()` 播放命中粒子/音效；新增 `AProjectileBullet`（命中 `head` 骨骼时爆头伤害翻倍，`ApplyDamage`）；角色新增 `Health/MaxHealth` + `ReceiveDamage`（OnTakeAnyDamage） |
| `b5f1254` | P5.11 Bullet Shells | `ACasing` 弹壳类（模拟物理 + 弹射冲量 + 碰撞音效 + 立即销毁）；武器 `AmmoEject` Socket 处生成弹壳 |
| `65194b7` | P5.12 Shell Physics | 弹壳改为落地后 `SetLifeSpan` 延迟销毁；静态数组 `AliveCasings` 限制场上最多 `MaxShells(50)` 个，超出时销毁最旧的 |
| `79d297b` | P5.13 Shell Physics Polish | 弹壳物理打磨 |

## P6 章节：HUD、准星与瞄准缩放（2026-08-17）

| 提交 | 小节 | 内容 |
|---|---|---|
| `7a4555a` | P6.2 HUD and player controller | `ACFDCHUD`（`FHUDPackage` 准星数据包 + `DrawCrosshair` 绘制，含五向准星贴图）；`ABlasterPlayerController` 空壳；`Weapon` 新增 5 个 Crosshair 贴图属性（public）；`SetHUDCrosshairs` 完整实现：贴图填充/清空、速度/空中/瞄准因子插值、扩散合成 |
| `6808591` | P6.3 Draw Crosshairs | 修正准星绘制：DrawTexture 坐标减半尺寸居中；上/下准星 spread 方向修正（屏幕 Y 轴向下：上为负、下为正）；准星颜色置白（此前 FLinearColor 默认黑色导致不显示） |
| `07a3f85` | Crosshair Spread | 因子注释完善；`Controller`/`HUD` 缓存（每帧 Cast → 一次）；射击因子插值衰减 |
| `6b95d61` | P6.5 Correcting the weapon rotation | 枪口对准准星命中点：`RightHandTransform`/`RightHandRotation`/`bLocallyControlled` 动画变量；`GetHitTarget()`；`TickComponent` 每帧 `TraceUnderCrosshairs` 更新 `HitTarget`（本地控制端）；ABP 消费 `RightHandRotation` + `bLocallyControlled` |
| `0d93b31` | some bug fix | 修复：`Hand_R` socket 在武器资产上不存在（改为 `GetBoneTransform(0)` 根骨骼位置，与参考回退行为一致）；`SetHUDCrosshairs` 移入 `IsLocallyControlled` 块；`FireButtonPressed` 补 `CrosshairShootingFactor = 0.75f`（射击扩散此前不生效） |
| `aa2d90e` | P6.6 Zoom while aiming | 瞄准缩放：`Weapon.h` 新增 `ZoomedFOV=30`/`ZoomInterpSpeed=20` + getter；`CombatComponent.*` 新增 `DefaultFOV`/`CurrentFOV`/`ZoomInterpSpeed`/`InterpFOV`（BeginPlay 捕获相机 FOV，瞄准时插值到武器 `ZoomedFOV`，松开回 `DefaultFOV`）；`BlasterCharacter.h` 新增 `GetFollowCamera()`；BP_BlasterCharacter / BP_AssaultRifle 资源更新 |
| `125e4d6` | P6.7 Shrink Crosshairs while Aiming | 瞄准收拢准星功能实际已在 P6.2（`7a4555a`）完成（`CrosshairAimFactor` 瞄准时插值至 0.58 并在 spread 合成中减法）；本提交仅为注释排版调整 |
| `187de8c` | P6.8 Disable crosshair color feedback | 新增空接口 `IInteractWithCrosshairsInterface`（`Interfaces/`），`ABlasterCharacter` 实现该接口；角色网格显式 `ECC_Visibility=Block`（准星射线可命中角色）；`TraceUnderCrosshairs` 中"命中角色变红"逻辑注释掉，准星颜色固定白色 |
| `7d7ea13` | P6.9 Hide Character when Camera is Close | 相机贴近角色时隐藏角色：`HideCameraIfCharacterClose`（仅本地控制端，相机与角色距离 < `CameraThreshold=200` 时隐藏网格 + 武器 `bOwnerNoSee`，Tick 每帧调用）；修复 `TraceUnderCrosshairs` 射线忽略自身角色（`FCollisionQueryParams::AddIgnoredActor`），抬头时枪口不再指向自己 |

## 阶段小结（当前进度）

- **已完成**：项目骨架 → Steam 联机插件（含 UE 5.5 `bUseLobbiesIfAvailable` 修复）→ 大厅/无缝旅行 → 角色基础移动 → 武器拾取与装备（复制 + RPC）→ 全套角色动画状态（蹲/跑/跳/瞄准/AimOffset/转体/FABRIK IK）→ 投射物射击全链路（生成/拖尾/命中/伤害）→ 弹壳物理 → HUD 准星（五向贴图 + 移动/空中/瞄准/射击四因子扩散）→ 枪口对准准星命中点（根骨骼锚点 + LookAt 插值）→ 瞄准缩放（FOV 插值）→ 交互接口 `IInteractWithCrosshairsInterface`（空接口，命中变红逻辑暂注释，准星固定白色）→ 相机贴近隐藏角色（`HideCameraIfCharacterClose`）→ 准星射线忽略自身。
- **尚未实现**（存在于 `Reference/`，待移植）：弹药/生命 HUD 叠加层、PlayerState、命中滞后补偿（Lag Compensation）、拾取物/增益（Pickups/Buffs）、队伍系统与夺旗模式（CTF）、淘汰与重生。
