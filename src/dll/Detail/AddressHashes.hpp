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

constexpr std::uint32_t GameInstance_SaveGame = 2463049284UL; // game::Instance::SaveGame
constexpr std::uint32_t Global_ExecuteProcess = 2203918127UL;
constexpr std::uint32_t GsmState_SessionActive_ReportErrorCode = 2141394294UL;

constexpr std::uint32_t CScriptingSystem_LoadScripts = 488317325UL;        // CScriptingSystem::LoadScripts
constexpr std::uint32_t CScriptingSystem_LoadModdedScripts = 2083532749UL; // CScriptingSystem::LoadModdedScripts
constexpr std::uint32_t CScriptingSystem_InitScriptMods = 2685284081UL;
constexpr std::uint32_t IGameSystem_OnPreGameSave = 3060142369UL; // game::IGameSystem::OnPreGameSave
constexpr std::uint32_t ScriptValidator_Validate = 898639042UL;
constexpr std::uint32_t SimpleSpecificStatListener_dtor = 1556287370UL;
} // namespace Hashes
