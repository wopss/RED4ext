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

bool _CScriptingSystem_LoadModdedScripts(void* aSystem, const RED4ext::CString& aPath, void* a3, void* a4, void* a5);
Hook CScriptingSystem_LoadModdedScripts(Hashes::CScriptingSystem_LoadModdedScripts,
                                        &_CScriptingSystem_LoadModdedScripts);

bool _CScriptingSystem_LoadModdedScripts(void* aSystem, const RED4ext::CString& aPath, void* a3, void* a4, void* a5)
{
    spdlog::trace("Loading scripts from '{}'", aPath.c_str());

    auto scriptCompilationSystem = App::Get()->GetScriptCompilationSystem();
    if (scriptCompilationSystem->HasModdedScriptsBlob() && scriptCompilationSystem->IsBaseScriptsBlob(aPath.c_str()))
    {
        const auto& moddedBlob = scriptCompilationSystem->GetModdedScriptsBlob();
        spdlog::info("Redirecting script blob load from '{}' to '{}'", aPath.c_str(), moddedBlob);

        const RED4ext::CString moddedPath = fmt::format("{}", moddedBlob);
        return CScriptingSystem_LoadModdedScripts(aSystem, moddedPath, a3, a4, a5);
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
