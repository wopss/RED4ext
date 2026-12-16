#include "SimpleSpecificStatListener.hpp"
#include "Detail/AddressHashes.hpp"
#include "Hook.hpp"

#include <fmt/format.h>
#include <fmt/std.h>

namespace
{
bool isAttached = false;

// The default constructor for gameSimpleSpecificStatListener does not initialize the field at offset +0x30; however,
// the destructor accesses and dereferences it without any safety checks. This hook prevents null dereferencing.

void _SimpleSpecificStatListener_dtor(uintptr_t aInstance);
Hook SimpleSpecificStatListener_dtor(Hashes::SimpleSpecificStatListener_dtor, &_SimpleSpecificStatListener_dtor);

void _SimpleSpecificStatListener_dtor(uintptr_t aInstance)
{
    if (aInstance)
    {
        auto field = *reinterpret_cast<void**>(aInstance + 0x30);
        if (field)
        {
            SimpleSpecificStatListener_dtor(aInstance);
        }
    }
}
} // namespace

bool Hooks::SimpleSpecificStatListener::Attach()
{
    spdlog::trace("Trying to attach the hook for gameSimpleSpecificStatListener destructor at {:#x}...",
                  SimpleSpecificStatListener_dtor.GetAddress());

    auto result = SimpleSpecificStatListener_dtor.Attach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not attach the hook for gameSimpleSpecificStatListener destructor. Detour error code: {}",
                      result);
    }
    else
    {
        spdlog::trace("The hook for gameSimpleSpecificStatListener destructor was attached");
    }

    isAttached = result == NO_ERROR;
    return isAttached;
}

bool Hooks::SimpleSpecificStatListener::Detach()
{
    if (!isAttached)
    {
        return false;
    }

    spdlog::trace("Trying to detach the hook for gameSimpleSpecificStatListener destructor at {:#x}...",
                  SimpleSpecificStatListener_dtor.GetAddress());

    auto result = SimpleSpecificStatListener_dtor.Detach();
    if (result != NO_ERROR)
    {
        spdlog::error("Could not detach the hook for gameSimpleSpecificStatListener destructor. Detour error code: {}",
                      result);
    }
    else
    {
        spdlog::trace("The hook for gameSimpleSpecificStatListener destructor was detached");
    }

    isAttached = result != NO_ERROR;
    return !isAttached;
}
