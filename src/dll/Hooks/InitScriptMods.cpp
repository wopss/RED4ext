#include "InitScriptMods.hpp"
#include "App.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"
#include "Systems/ScriptCompilationSystem.hpp"

#include <fmt/format.h>
#include <fmt/std.h>

namespace
{
bool isAttached = false;

struct ModEnv
{
    RED4ext::CString scriptBlob;       // 00
    RED4ext::CString modDir;           // 20
    RED4ext::DynArray<uint32_t> unk40; // 40
    uint8_t unk50;                     // 50
    void* unk58;                       // 58
    uint8_t unk60;                     // 60
    void* unk68;                       // 68
    void* unk70;                       // 70 - Mod scripts blob (CScriptedDataEnvironment)
    RED4ext::DynArray<uint64_t> unk78; // 78
};
RED4EXT_ASSERT_SIZE(ModEnv, 0x88);

bool _CScriptingSystem_InitScriptMods(void* aSystem, RED4ext::DynArray<ModEnv*>& aModEnvs,
                                      RED4ext::DynArray<RED4ext::CString>& aModPaths, const RED4ext::CString& aRootDir,
                                      const RED4ext::CString& aRootBlob);
Hook CScriptingSystem_InitScriptMods(Hashes::CScriptingSystem_InitScriptMods, &_CScriptingSystem_InitScriptMods);

bool _CScriptingSystem_InitScriptMods(void* aSystem, RED4ext::DynArray<ModEnv*>& aModEnvs,
                                      RED4ext::DynArray<RED4ext::CString>& aModPaths, const RED4ext::CString& aRootDir,
                                      const RED4ext::CString& aRootBlob)
{
    auto scriptCompilationSystem = App::Get()->GetScriptCompilationSystem();
    if (scriptCompilationSystem->IsRedscriptBlob(aRootBlob.c_str()))
    {
        const RED4ext::CString blobPath = fmt::format("{}", scriptCompilationSystem->GetOriginalBlob());
        spdlog::trace("Using the original blob path '{}' instead of '{}' for mod.io mods validation", aRootBlob.c_str(),
                      blobPath.c_str());

        return CScriptingSystem_InitScriptMods(aSystem, aModEnvs, aModPaths, aRootDir, blobPath);
    }

    return CScriptingSystem_InitScriptMods(aSystem, aModEnvs, aModPaths, aRootDir, aRootBlob);
}
} // namespace

bool Hooks::InitScriptMods::Attach()
{
    spdlog::trace("Trying to attach the hook for init mod.io mods at {:#x}...",
                  CScriptingSystem_InitScriptMods.GetAddress());

    auto result = CScriptingSystem_InitScriptMods.Attach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not attach the hook for init mod.io mods. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for init mod.io mods was attached");
    }

    isAttached = result == NO_ERROR;
    return isAttached;
}

bool Hooks::InitScriptMods::Detach()
{
    if (!isAttached)
    {
        return false;
    }

    spdlog::trace("Trying to detach the hook for init mod.io mods at {:#x}...",
                  CScriptingSystem_InitScriptMods.GetAddress());

    auto result = CScriptingSystem_InitScriptMods.Detach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not detach the hook for init mod.io mods. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for init mod.io mods was detached");
    }

    isAttached = result != NO_ERROR;
    return !isAttached;
}
