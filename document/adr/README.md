# 架构决策记录（ADR）

> 记录项目中的重要架构决策：背景、决策、后果、备选方案。每条 ADR 独立成文，按编号递增。
> 参考格式：Michael Nygard 的 ADR 模板（状态/上下文/决策/后果）。

## 索引

| ADR | 标题 | 状态 | 关联提交 |
|---|---|---|---|
| [ADR-001](ADR-001.md) | 使用 Steam Online Subsystem 联机 | 已接受 | `05873e2` |
| [ADR-002](ADR-002.md) | 自研 MultiplayerSessions 插件封装会话生命周期 | 已接受 | `16d649d` |
| [ADR-003](ADR-003.md) | 修复 UE 5.5 Steam JoinSession reason 5 | 已接受 | `c170bc7` |
| [ADR-004](ADR-004.md) | 用 MatchType 过滤缓解 AppId 480 搜索污染 | 已接受 | `c170bc7` |
| [ADR-005](ADR-005.md) | 射击命中判定走服务端 RPC（客户端 Trace → ServerFire → MulticastFire） | 已接受 | `86ef740` |
| [ADR-006](ADR-006.md) | 武器 socket 缺失时用 `GetBoneTransform(0)` 替代 | 已接受 | `0d93b31` |
| [ADR-007](ADR-007.md) | 准星命中变红功能移除，保留接口 | 已接受 | `187de8c` |
| [ADR-008](ADR-008.md) | 角色网格 Block Visibility + 射线忽略自身 | 已接受 | `187de8c` / `7d7ea13` |

## 约定

- **状态**：提议 / 已接受 / 已废弃 / 已替代
- 新 ADR 从 `ADR-009` 开始编号，需更新本索引
- ADR 记录的是"为什么这样做"，不是"怎么做"（怎么做看代码和类参考）
