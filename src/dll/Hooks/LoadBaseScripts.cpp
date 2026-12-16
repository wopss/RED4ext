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

bool _CScriptingSystem_LoadBaseScripts(void* aSystem, const RED4ext::CString& aPath, const RED4ext::CString& a3,
                                       void* aReporter);
Hook CScriptingSystem_LoadBaseScripts(Hashes::CScriptingSystem_LoadScripts, &_CScriptingSystem_LoadBaseScripts);

bool _CScriptingSystem_LoadBaseScripts(void* aSystem, const RED4ext::CString& aPath, const RED4ext::CString& a3,
                                       void* aReporter)
{
    spdlog::trace("Loading scripts from '{}'", aPath.c_str());

    auto scriptCompilationSystem = App::Get()->GetScriptCompilationSystem();
    if (scriptCompilationSystem->HasModdedScriptsBlob() && scriptCompilationSystem->IsBaseScriptsBlob(aPath.c_str()))
    {
        const auto& moddedBlob = scriptCompilationSystem->GetModdedScriptsBlob();
        spdlog::info("Redirecting script blob load from '{}' to '{}'", aPath.c_str(), moddedBlob);

        const RED4ext::CString moddedPath = fmt::format("{}", moddedBlob);
        return CScriptingSystem_LoadBaseScripts(aSystem, moddedPath, a3, aReporter);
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
