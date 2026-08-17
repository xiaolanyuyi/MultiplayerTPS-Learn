# Blaster

基于 **Unreal Engine 5.5** 的第三人称多人射击游戏（TPS），使用 C++ / Enhanced Input / 网络复制 / Steam Online Subsystem 开发，包含完整的联机大厅、武器装备、射击与 HUD 系统。

> 本项目是学习项目，参照 `Reference/`（参考实现，模块名 `Muzimi`）逐小节移植与重构。

## 技术栈

| 项目 | 说明 |
|---|---|
| 引擎 | Unreal Engine 5.5.x（`E:\Program Files\Epic Games\UE_5.5`） |
| 语言 | C++（UHT 反射）+ 少量蓝图逻辑 |
| 输入 | Enhanced Input |
| 联机 | Steam Online Subsystem（`SteamDevAppId=480`，Spacewar 测试 AppID） |
| 会话 | 自研插件 `Plugins/MultiplayerSessions` |
| 工具 | Visual Studio 2022 |

## 功能清单

- 联机大厅：创建/搜索/加入会话（按 MatchType 过滤）
- 角色：移动、跳跃、蹲伏、瞄准、第三人称动画状态机（AimOffset / 转体 / FABRIK IK / 持枪姿态）
- 武器：拾取（AreaSphere + 提示 Widget）、装备（复制 + RPC）、瞄准缩放（FOV 插值）
- 射击：投射物 + 弹壳，命中判定走服务端 RPC，爆头伤害翻倍
- HUD：五向准星（速度/空中/瞄准/射击四因子扩散）、枪口指向准星命中点
- 相机：相机贴近角色时自动隐藏角色（防遮挡）
- 网络：角色/武器状态复制、NetUpdateFrequency 调优、命中点 `FVector_NetQuantize` 传输

## 环境要求

- Unreal Engine 5.5（本机路径 `E:\Program Files\Epic Games\UE_5.5`）
- Visual Studio 2022（C++ 游戏开发工作负载）
- Steam 客户端（联机测试需要；`AppId=480` 为 Spacewar 免费测试 AppId）

## 构建

```powershell
& "E:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" BlasterEditor Win64 Development -Project="E:\01UE project\Blaster\Blaster.uproject" -WaitMutex
```

编辑器内运行（PIE 单机测试）：

1. 打开 `Blaster.uproject`
2. 打开 `Starter` 或 `BlasterMap`
3. 点击 Play

## 联机测试（Steam）

同一台机器需开两个 Steam 账号（或使用两个进程），两边都需要 Steam 客户端在线：

1. **Host**：运行游戏 → 主菜单点 Host → 进入 Lobby
2. **Client**：运行第二个实例 → 点 Join → 自动搜索并加入
3. Lobby 满 2 人后自动 `ServerTravel` 到游戏地图

> 注意：客户端与主机必须使用**同一个构建版本**（BuildUniqueId 过滤），跨版本会搜不到会话。搜索使用 `MatchType="Battle_yuyi"` 过滤，与 `SteamDevAppId=480` 保持一致。

## 目录结构

```
Blaster/
├── Source/Blaster/         # 游戏主模块（角色/战斗组件/武器/HUD/GameMode/接口）
├── Plugins/MultiplayerSessions/  # 联机会话插件
├── Content/                # 资源（地图/蓝图/动画/特效）
├── Config/                 # 配置文件（含联机配置）
├── Reference/              # 参考实现（Muzimi 模块，权威参照）
└── document/               # 项目文档（结构/类参考/提交记录/ADR）
```

## 文档索引

| 文档 | 说明 |
|---|---|
| `AGENTS.md` | 项目开发指南（Agent/开发者必读） |
| `document/PROJECT_STRUCTURE.md` | 项目结构、联机架构、会话生命周期、已知问题 |
| `document/CLASS_REFERENCE.md` | 类参考（每个类的职责与关键成员） |
| `document/GIT_COMMIT_LOG.md` | 按课程小节整理的提交记录 |
| `document/adr/` | 架构决策记录（ADR） |
| `Reference/` | 参考实现源码（权威参照） |

## 已知问题与限制

- 会话搜索依赖 `SteamDevAppId=480`（Spacewar），搜索结果可能被其他项目污染，已用 MatchType 过滤缓解
- UE 5.5 Steam `JoinSession` 存在 reason 5 问题，插件内已做兼容修复（见 ADR-003）
- 客户端与主机需同一构建版本才能互相发现
- 更多细节见 `document/PROJECT_STRUCTURE.md` 第 6 节

## 构建/测试命令速查

```powershell
# 构建编辑器目标
& "E:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" BlasterEditor Win64 Development -Project="E:\01UE project\Blaster\Blaster.uproject" -WaitMutex

# 查看日志
Saved\Logs\Blaster.log
```

## 学习资源

- 参考实现：`Reference/`（模块 `Muzimi`，近最终版本，含滞后补偿、拾取物、CTF 等未移植内容）
- 本项目是逐步移植的，提交历史按课程小节命名（`P4.x` / `P5.x` / `P6.x`），可对照 `GIT_COMMIT_LOG.md` 学习
