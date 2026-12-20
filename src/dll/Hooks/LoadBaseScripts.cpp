#include "LoadBaseScripts.hpp"
#include "App.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"
#include "Systems/ScriptCompilationSystem.hpp"

#include <fmt/format.h>
#include <fmt/std.h>

namespace
{
bool isAttached = false;

// This hook is executed when mods are configured via the in-game mod.io menu, if no script mods are enabled.

bool _CScriptingSystem_LoadBaseScripts(void* aSystem, const RED4ext::CString& aPath, const RED4ext::CString& a3,
                                       void* aReporter);
Hook CScriptingSystem_LoadBaseScripts(Hashes::CScriptingSystem_LoadScripts, &_CScriptingSystem_LoadBaseScripts);

bool _CScriptingSystem_LoadBaseScripts(void* aSystem, const RED4ext::CString& aPath, const RED4ext::CString& a3,
                                       void* aReporter)
{
    spdlog::info("The scripting system is loading base scripts blob '{}' without mod.io script mods", aPath.c_str());

    auto scriptCompilationSystem = App::Get()->GetScriptCompilationSystem();
    if (scriptCompilationSystem->HasRedscriptBlob() && !scriptCompilationSystem->IsRedscriptBlob(aPath.c_str()))
    {
        const RED4ext::CString blobPath = fmt::format("{}", scriptCompilationSystem->GetRedscriptBlob());
        spdlog::info("Redirecting the base scripts blob '{}' to the redscript blob '{}'", aPath.c_str(),
                     blobPath.c_str());

        return CScriptingSystem_LoadBaseScripts(aSystem, blobPath, a3, aReporter);
    }

    return CScriptingSystem_LoadBaseScripts(aSystem, aPath, a3, aReporter);
}
} // namespace

bool Hooks::LoadBaseScripts::Attach()
{
    spdlog::trace("Trying to attach the hook for load script blob at {:#x}...",
                  CScriptingSystem_LoadBaseScripts.GetAddress());

    auto result = CScriptingSystem_LoadBaseScripts.Attach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not attach the hook for load script blob. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for load script blob was attached");
    }

    isAttached = result == NO_ERROR;
    return isAttached;
}

bool Hooks::LoadBaseScripts::Detach()
{
    if (!isAttached)
    {
        return false;
    }

    spdlog::trace("Trying to detach the hook for load script blob at {:#x}...",
                  CScriptingSystem_LoadBaseScripts.GetAddress());

    auto result = CScriptingSystem_LoadBaseScripts.Detach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not detach the hook for load script blob. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for load script blob was detached");
    }

    isAttached = result != NO_ERROR;
    return !isAttached;
}
