#include "LoadScripts.hpp"
#include "Addresses.hpp"
#include "App.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"
#include "Systems/ScriptCompilationSystem.hpp"

#include <fmt/format.h>
#include <fmt/std.h>

#include <string>

namespace
{
bool isAttached = false;

// This hook is executed when scripts are loaded for the first time after game launch.

bool _CBaseEngine_LoadScripts(RED4ext::CBaseEngine* aEngine, const RED4ext::CString& aPath, uint64_t aTimestamp,
                              uint64_t a4, bool a5);
Hook CBaseEngine_LoadScripts(Hashes::CBaseEngine_LoadScripts, &_CBaseEngine_LoadScripts);

bool _CBaseEngine_LoadScripts(RED4ext::CBaseEngine* aEngine, const RED4ext::CString& aPath, uint64_t aTimestamp,
                              uint64_t a4, bool a5)
{
    if (aPath.Length())
    {
        spdlog::trace("The engine is loading the scripts blob from '{}'", aPath.c_str());
    }
    else
    {
        spdlog::trace("The engine is loading the scripts blob from the default path");
    }

    const auto scriptCompilationSystem = App::Get()->GetScriptCompilationSystem();

    if (scriptCompilationSystem->HasRedscriptBlob())
    {
        const RED4ext::CString blobPath = fmt::format("{}", scriptCompilationSystem->GetRedscriptBlob());
        spdlog::info("Redirecting the base scripts blob '{}' to the redscript blob '{}'", aPath.c_str(),
                     blobPath.c_str());

        return CBaseEngine_LoadScripts(aEngine, blobPath, aTimestamp, a4, a5);
    }

    if (scriptCompilationSystem->HasCustomBlob())
    {
        const RED4ext::CString blobPath = fmt::format("{}", scriptCompilationSystem->GetCustomBlob());
        spdlog::trace("Redirecting the base scripts blob '{}' to the custom blob '{}'", aPath.c_str(),
                      blobPath.c_str());

        return CBaseEngine_LoadScripts(aEngine, blobPath, aTimestamp, a4, a5);
    }

    return CBaseEngine_LoadScripts(aEngine, aPath, aTimestamp, a4, a5);
}
} // namespace

bool Hooks::LoadScripts::Attach()
{
    spdlog::trace("Trying to attach the hook for load scripts at {:#x}...", CBaseEngine_LoadScripts.GetAddress());

    auto result = CBaseEngine_LoadScripts.Attach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not attach the hook for load scripts. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for load scripts was attached");
    }

    isAttached = result == NO_ERROR;
    return isAttached;
}

bool Hooks::LoadScripts::Detach()
{
    if (!isAttached)
    {
        return false;
    }

    spdlog::trace("Trying to detach the hook for load scripts at {:#x}...", CBaseEngine_LoadScripts.GetAddress());

    auto result = CBaseEngine_LoadScripts.Detach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not detach the hook for load scripts. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for load scripts was detached");
    }

    isAttached = result != NO_ERROR;
    return !isAttached;
}
