#include "CollectSaveableSystems.hpp"
#include "Addresses.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"
#include "stdafx.hpp"

#include <array>
#include <cstddef>

namespace
{
bool isAttached = false;

// Patch 2.51 inlined GameInstance::CollectSaveableSystems into its caller (PreSaveSystems). The caller allocates a
// fixed buffer for 160 system pointers and copies every non-null entry of GameInstance::systemInstances into it
// without a bounds check, so more than 160 systems overflows the heap.
//
// The caller only uses its first argument to read the systems array (+0x38 data, +0x44 size), so instead of
// mutating the real GameInstance (which other threads may read) we hand it a fake instance that only exposes a
// filtered array. Systems whose PreSave is the default stub (returns 0) are skipped; the PreSave job only records
// systems whose PreSave returns 1, so dropping them does not change the save result.
struct RawHandle
{
    void* instance;
    void* refCount;
};
static_assert(sizeof(RawHandle) == 0x10);

struct FakeGameInstance
{
    std::uint8_t unk00[0x38];
    RawHandle* entries; // 38
    std::uint32_t capacity; // 40
    std::uint32_t size; // 44
};
static_assert(offsetof(FakeGameInstance, entries) == 0x38);
static_assert(offsetof(FakeGameInstance, size) == 0x44);

void _PreSaveSystems(void* aGameInstance, void* a2, void* a3, void* a4);
Hook<decltype(&_PreSaveSystems)> GameInstance_CollectSaveableSystems(Hashes::GameInstance_PreSaveSystems,
                                                                     &_PreSaveSystems);

void _PreSaveSystems(void* aGameInstance, void* a2, void* a3, void* a4)
{
    static constexpr std::uint32_t MaxSaveableSystems = 160;
    static constexpr auto PreSaveVFuncIndex = 0x130 / sizeof(uintptr_t);

    const auto* systems = reinterpret_cast<const FakeGameInstance*>(aGameInstance);

    std::uint32_t nonNullCount = 0;
    for (std::uint32_t i = 0; i < systems->size; ++i)
    {
        if (systems->entries[i].instance)
            ++nonNullCount;
    }

    if (nonNullCount <= MaxSaveableSystems)
    {
        GameInstance_CollectSaveableSystems(aGameInstance, a2, a3, a4);
        return;
    }

    static RED4ext::UniversalRelocPtr<uint8_t> DefaultPreSave(Hashes::IGameSystem_DefaultPreSave);
    const auto defaultPreSaveVFunc = reinterpret_cast<uintptr_t>(DefaultPreSave.GetAddr());

    std::array<RawHandle, MaxSaveableSystems> filtered{};
    FakeGameInstance fake{};
    fake.entries = filtered.data();
    fake.capacity = MaxSaveableSystems;

    for (std::uint32_t i = 0; i < systems->size && fake.size < MaxSaveableSystems; ++i)
    {
        const auto& handle = systems->entries[i];
        if (!handle.instance)
            continue;

        auto systemVFT = *reinterpret_cast<uintptr_t**>(handle.instance);
        if (systemVFT[PreSaveVFuncIndex] == defaultPreSaveVFunc)
            continue;

        filtered[fake.size++] = handle;
    }

    spdlog::warn("{} game systems exceed the save limit of {}, passing {} systems with a custom PreSave",
                 nonNullCount, MaxSaveableSystems, fake.size);

    GameInstance_CollectSaveableSystems(&fake, a2, a3, a4);
}
} // namespace

bool Hooks::CollectSaveableSystems::Attach()
{
    spdlog::trace("Trying to attach the hook for collect saveable systems at {:#x}...",
                  GameInstance_CollectSaveableSystems.GetAddress());

    auto result = GameInstance_CollectSaveableSystems.Attach();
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
                  GameInstance_CollectSaveableSystems.GetAddress());

    auto result = GameInstance_CollectSaveableSystems.Detach();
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
