#include "LoadModdedScripts.hpp"
#include "App.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"
#include "Systems/ScriptCompilationSystem.hpp"

#include <fmt/format.h>
#include <fmt/std.h>

namespace
{
bool isAttached = false;

// This hook is executed when mods are configured via the in-game mod.io menu, if at least one script mod is enabled.

bool _CScriptingSystem_LoadModdedScripts(void* aSystem, const RED4ext::CString& aPath, void* a3, void* a4, void* a5);
Hook CScriptingSystem_LoadModdedScripts(Hashes::CScriptingSystem_LoadModdedScripts,
                                        &_CScriptingSystem_LoadModdedScripts);

bool _CScriptingSystem_LoadModdedScripts(void* aSystem, const RED4ext::CString& aPath, void* a3, void* a4, void* a5)
{
    spdlog::info("The scripting system is loading base scripts blob '{}' with mod.io script mods", aPath.c_str());

    auto scriptCompilationSystem = App::Get()->GetScriptCompilationSystem();
    if (scriptCompilationSystem->HasRedscriptBlob() && !scriptCompilationSystem->IsRedscriptBlob(aPath.c_str()))
    {
        const RED4ext::CString blobPath = fmt::format("{}", scriptCompilationSystem->GetRedscriptBlob());
        spdlog::info("Redirecting the base scripts blob '{}' to the redscript blob '{}'", aPath.c_str(),
                     blobPath.c_str());

        return CScriptingSystem_LoadModdedScripts(aSystem, blobPath, a3, a4, a5);
    }

    return CScriptingSystem_LoadModdedScripts(aSystem, aPath, a3, a4, a5);
}
} // namespace

bool Hooks::LoadModdedScripts::Attach()
{
    spdlog::trace("Trying to attach the hook for load script blob at {:#x}...",
                  CScriptingSystem_LoadModdedScripts.GetAddress());

    auto result = CScriptingSystem_LoadModdedScripts.Attach();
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

bool Hooks::LoadModdedScripts::Detach()
{
    if (!isAttached)
    {
        return false;
    }

    spdlog::trace("Trying to detach the hook for load script blob at {:#x}...",
                  CScriptingSystem_LoadModdedScripts.GetAddress());

    auto result = CScriptingSystem_LoadModdedScripts.Detach();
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
