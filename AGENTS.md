# Blaster — Project Guide (Global Instructions)

This file is loaded into every agent session. Read it first, and follow it proactively.

## Project Overview
Blaster is an Unreal Engine 5 (5.5.x) third-person multiplayer shooter (C++ / Enhanced Input / Replication / Steam Online Subsystem). The live, in-development source lives under `Source/Blaster`. Networking runs through `Plugins/MultiplayerSessions` (Steam, `SteamDevAppId=480` in `Config/DefaultEngine.ini`).

## Reference Code — IMPORTANT
`Reference/` contains the reference/canonical implementation (a near-final build of this game, module named `Muzimi`). It is git-tracked and the best source of truth for architecture, patterns, naming, and replication idioms.

- `Reference/Public/...` — headers (classes, shared types/enums in `MuzimiTypes`).
- `Reference/Private/...` — implementation, organized by subsystem (Character, Weapon, Combat, HUD, GameMode, Pickups, CaptureTheFlag, PlayerController, PlayerState, etc.).
- The active project re-implements this reference module incrementally. **Before writing or modifying game logic, search `Reference/` first** (e.g. `CombatComponent`, `Weapon`, `Projectile`, `LagCompensation`, `Pickup`, `TeamGameMode`, `MuzimiCharacter`) and mirror the reference approach in `Source/Blaster`.
- When porting, rename the `Muzimi` prefix to `Blaster` (e.g. `MuzimiCharacter` → `BlasterCharacter`) and fold `MuzimiTypes` enums into the new code. `Muzimi.Build.cs` deps map 1:1 to `Blaster.Build.cs` (already includes Niagara, UMG, OnlineSubsystemSteam — most ports need no Build.cs changes).

## Current Implementation State
`Source/Blaster` currently implements: Character (`Character/`), `CombatComponent` (`Components/`), Weapons (`Weapon/`: base `Weapon`, `ProjectileWeapon`, `Projectile`, `ProjectileBullet`, `Casing`), GameModes (Lobby/Blaster), `OverheadWidget` (HUD), and the animation instance (incl. AimOffset / Turning-in-Place / FABRIK IK). Still in `Reference/` only and must be ported: hitscan weapons, pickups, buffs, lag compensation, HUD overlay (crosshair/ammo), PlayerState/Controller, teams, CTF, elimination/respawn. Don't assume an active-project class exists — check `Reference/` first.

## Repo-Specific Gotchas
- `document/PROJECT_STRUCTURE.md` (Chinese) contains the full session-lifecycle analysis and known pitfalls — read it before touching networking code. `.agents/` and `document/` are **gitignored** (local-only; other machines won't have them) but `Reference/` and `Plugins/` are tracked.
- Known UE 5.5 Steam bug: `bUseLobbiesIfAvailable` isn't serialized into lobby data, so client `JoinSession` fails with reason 5 (UnknownError). Fixed in `Plugins/MultiplayerSessions/.../MultiplayerSessionsSubsystem.cpp` (`OnFindSessionsComplete` normalizes `bUseLobbiesIfAvailable = bUsesPresence`). Preserve this fix; don't regress it.
- Sessions are filtered by a custom `MatchType` session setting (default `"Battle_yuyi"` in `UMenu::MenuSetup`). Host and client must use the same `MatchType`, same AppId (480 = shared Spacewar, search results are polluted), and same build id.
- UE source comments in `Plugins/MultiplayerSessions/` are in Chinese; keep existing comments intact.

## Conventions
- Match the code style and patterns found in both `Source/Blaster` and `Reference/`.
- Do not add code comments unless asked.
- Commit messages follow the existing `P{section}.{lesson} <title>` pattern (e.g. `P4.17 Using Our Aim Offsets`) — inspect `git log` before committing.
- Follow the skills under `.agents/skills/` (UE C++ authoring, live debugging, tests) and consult `.agents/skills/.../reference/*.md` for UE conventions when relevant.

## Build / Verify
- UE C++ project. Prefer Rider MCP tools (IDE diagnostics) over full builds when available.
- Manual build: `& "E:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" BlasterEditor Win64 Development -Project="E:\01UE project\Blaster\Blaster.uproject" -WaitMutex`
- Logs: `Saved\Logs\Blaster.log`. For networking issues, add `[Core.Log] LogOnlineSession=Verbose`, `LogOnline=Verbose` to `DefaultEngine.ini` and search for `JoinLobby` / `Found X lobbies` / `Unable to parse search result`.
- Only commit when explicitly asked.
