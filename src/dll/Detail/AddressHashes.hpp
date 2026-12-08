#pragma once
#include <cstdint>

namespace Hashes
{
constexpr std::uint32_t WinMain = 240386859ul;
constexpr std::uint32_t QuickExit = 388826167ul;

constexpr std::uint32_t AssertionFailed = 4285205681UL;

constexpr std::uint32_t CBaseEngine_InitScripts = 4154533426UL;
constexpr std::uint32_t CBaseEngine_LoadScripts = 280894982UL;

constexpr std::uint32_t CGameApplication_AddState = 4223801011UL;

// 2.51: CollectSaveableSystems was inlined into its caller (SaveGame / PreSaveSystems).
constexpr std::uint32_t GameInstance_PreSaveSystems = 2463049284UL;
constexpr std::uint32_t Global_ExecuteProcess = 2203918127UL;
constexpr std::uint32_t GsmState_SessionActive_ReportErrorCode = 2141394294UL;

// 2.51: IGameSystem vtable is no longer exported; this is the default IGameSystem::PreSave stub (xor eax, eax; ret).
constexpr std::uint32_t IGameSystem_DefaultPreSave = 3060142369UL;
constexpr std::uint32_t ScriptBundle_LoadFromFile = 3339589204UL;
constexpr std::uint32_t ScriptValidator_Validate = 898639042UL;
} // namespace Hashes
