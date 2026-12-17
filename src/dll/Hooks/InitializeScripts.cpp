#include "InitializeScripts.hpp"
#include "Addresses.hpp"
#include "App.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"
#include "Systems/ScriptCompilationSystem.hpp"

namespace
{
bool isAttached = false;

bool _CBaseEngine_InitializeScripts(RED4ext::CBaseEngine* aThis, const RED4ext::CString& aScriptsBlobPath, int8_t a3,
                                    int16_t a4, bool a5);
Hook<decltype(&_CBaseEngine_InitializeScripts)> CBaseEngine_InitializeScripts(Hashes::CBaseEngine_InitializeScripts,
                                                                              &_CBaseEngine_InitializeScripts);

bool _CBaseEngine_InitializeScripts(RED4ext::CBaseEngine* aThis, const RED4ext::CString& aScriptsBlobPath, int8_t a3,
                                    int16_t a4, bool a5)
{
    if (!aScriptsBlobPath.Length())
    {
        return CBaseEngine_InitializeScripts(aThis, aScriptsBlobPath, a3, a4, a5);
    }

    spdlog::info("The game is initializing its scripts from '{}'", aScriptsBlobPath.c_str());

    auto scriptCompilationSystem = App::Get()->GetScriptCompilationSystem();
    scriptCompilationSystem->SetScriptsBlob(aScriptsBlobPath.c_str());

    bool result = CBaseEngine_InitializeScripts(aThis, "", a3, a4, a5);
    aThis->scriptsBlobPath = aScriptsBlobPath;

    return result;
}
} // namespace

bool Hooks::InitializeScripts::Attach()
{
    spdlog::trace("Trying to attach the hook for initialize scripts at {:#x}...",
                  CBaseEngine_InitializeScripts.GetAddress());

    auto result = CBaseEngine_InitializeScripts.Attach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not attach the hook for initialize scripts. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for initialize scripts was attached");
    }

    isAttached = result == NO_ERROR;
    return isAttached;
}

bool Hooks::InitializeScripts::Detach()
{
    if (!isAttached)
    {
        return false;
    }

    spdlog::trace("Trying to detach the hook for initialize scripts at {:#x}...",
                  CBaseEngine_InitializeScripts.GetAddress());

    auto result = CBaseEngine_InitializeScripts.Detach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not detach the hook for initialize scripts. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for initialize scripts was detached");
    }

    isAttached = result != NO_ERROR;
    return !isAttached;
}
