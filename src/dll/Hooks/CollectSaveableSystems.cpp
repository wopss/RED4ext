#include "CollectSaveableSystems.hpp"
#include "Addresses.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"
#include "stdafx.hpp"

namespace
{
bool isAttached = false;

void _SaveGame(RED4ext::GameInstance* aGameInstance, void* a2, void* a3, void* a4, void* a5);
Hook<decltype(&_SaveGame)> GameInstance_SaveGame(Hashes::GameInstance_SaveGame, &_SaveGame);

void _SaveGame(RED4ext::GameInstance* aGameInstance, void* a2, void* a3, void* a4, void* a5)
{
    static constexpr auto MaxSaveableSystems = 160;
    static constexpr auto PreSaveVFuncIndex = 0x130 / sizeof(uintptr_t);

    static RED4ext::UniversalRelocPtr<void> DefaultPreSaveVFunc(Hashes::IGameSystem_OnPreGameSave);
    static auto DefaultPreSaveVFuncAddr = reinterpret_cast<uintptr_t>(DefaultPreSaveVFunc.GetAddr());

    struct GameInstanceImpostor
    {
        uint8_t pad00[offsetof(RED4ext::GameInstance, systemInstances)]{};
        RED4ext::DynArray<RED4ext::Handle<RED4ext::IScriptable>> systemInstances;
    };

    GameInstanceImpostor impostor;

    for (const auto& system : aGameInstance->systemInstances)
    {
        auto systemVFT = *reinterpret_cast<uintptr_t**>(system.instance);

        if (systemVFT[PreSaveVFuncIndex] == DefaultPreSaveVFuncAddr)
        {
            continue;
        }

        impostor.systemInstances.PushBack(system);
    }

    if (impostor.systemInstances.size() > MaxSaveableSystems)
    {
        spdlog::warn(
            "The number of saveable systems has reached game capacity. Only the first {} out of {} will be saved.",
            MaxSaveableSystems, impostor.systemInstances.Size());

        impostor.systemInstances.Erase(impostor.systemInstances.Begin() + MaxSaveableSystems,
                                       impostor.systemInstances.End());
    }

    return GameInstance_SaveGame(reinterpret_cast<RED4ext::GameInstance*>(&impostor), a2, a3, a4, a5);
}
} // namespace

bool Hooks::CollectSaveableSystems::Attach()
{
    spdlog::trace("Trying to attach the hook for collect saveable systems at {:#x}...",
                  GameInstance_SaveGame.GetAddress());

    auto result = GameInstance_SaveGame.Attach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not attach the hook for collect saveable systems. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for collect saveable systems was attached");
    }

    isAttached = result == NO_ERROR;
    return isAttached;
}

bool Hooks::CollectSaveableSystems::Detach()
{
    if (!isAttached)
    {
        return false;
    }

    spdlog::trace("Trying to detach the hook for collect saveable systems at {:#x}...",
                  GameInstance_SaveGame.GetAddress());

    auto result = GameInstance_SaveGame.Detach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not detach the hook for collect saveable systems. Detour error code: {}", result);
    }
    else
    {
        spdlog::trace("The hook for collect saveable systems was detached");
    }

    isAttached = result != NO_ERROR;
    return !isAttached;
}
