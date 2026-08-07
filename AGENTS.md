# Blaster — Project Guide (Global Instructions)

This file is loaded into every agent session. Read it first, and follow it proactively.

## Project Overview
Blaster is an Unreal Engine 5 third-person multiplayer shooter (C++ / Enhanced Input / Replication). The live, in-development source lives under `Source/Blaster`.

## Reference Code — IMPORTANT
`Reference/` contains the reference/canonical implementation (a near-final build of this game, module named `Muzimi`). **Agents MUST consult this directory before writing or modifying game logic**, to match the existing architecture, patterns, naming, and replication idioms.

- `Reference/Public/...` — headers (classes, types in `MuzimiTypes`, enums, interfaces).
- `Reference/Private/...` — implementation, organized by subsystem (Character, Weapon, Combat, HUD, GameMode, Pickups, CaptureTheFlag, PlayerController, PlayerState, etc.).
- The active project re-implements this reference module. When unsure how to structure something, mirror `Reference/`.

When a task touches game systems, proactively search `Reference/` first (e.g. `grep`/`glob` for `CombatComponent`, `Weapon`, `Projectile`, `LagCompensation`, `Pickup`, `TeamGameMode`, `MuzimiCharacter`, etc.) and reuse the reference approach in `Source/Blaster`.

## Conventions
- Match the code style and patterns found in both `Source/Blaster` and `Reference/`.
- Do not add code comments unless asked.
- Follow the skills under `.agents/skills/` (UE C++ authoring, live debugging, tests) and consult `.agents/skills/.../reference/*.md` for UE conventions when relevant.

## Build / Verify
- UE C++ project. Prefer Rider MCP tools (IDE diagnostics) over full builds when available.
- Only commit when explicitly asked.
