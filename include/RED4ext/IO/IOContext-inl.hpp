#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/IO/IOContext.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE void RED4ext::IOContext::RequestCancel()
{
    // Same as the game's IO::IOContext::RequestCancel, which is inlined since 2.51.
    static UniversalRelocPtr<uint32_t> flags(Detail::AddressHashes::IOContext_Flags);

    if ((*flags.GetAddr() & 8) != 0 || unk88 == -1 || cancelRequested)
    {
        return;
    }

    cancelRequested = true;

    if (operation)
    {
        using Cancel_t = void (*)(void*);
        (*static_cast<Cancel_t**>(operation))[2](operation);
    }
}
