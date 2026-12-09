#pragma once
#include <cstdint>

namespace Hashes
{
constexpr std::uint32_t WinMain = 240386859ul;
constexpr std::uint32_t QuickExit = 388826167ul;

constexpr std::uint32_t AssertionFailed = 4285205681UL;

constexpr std::uint32_t CBaseEngine_InitScripts = 2875532677UL;
constexpr std::uint32_t CBaseEngine_LoadScripts = 3570081113UL;

constexpr std::uint32_t CGameApplication_AddState = 4223801011UL;

constexpr std::uint32_t GameInstance_SaveGame = 2463049284UL; // game::Instance::SaveGame
constexpr std::uint32_t Global_ExecuteProcess = 2203918127UL;
constexpr std::uint32_t GsmState_SessionActive_ReportErrorCode = 2141394294UL;

constexpr std::uint32_t IGameSystem_OnPreGameSave = 3060142369UL; // game::IGameSystem::OnPreGameSave
constexpr std::uint32_t ScriptBundle_LoadFromFile = 3339589204UL;
constexpr std::uint32_t ScriptValidator_Validate = 898639042UL;
} // namespace Hashes
