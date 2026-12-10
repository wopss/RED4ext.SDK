#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/IO/IOContext.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE void RED4ext::IOContext::RequestCancel()
{
    static UniversalRelocPtr<EIOFlags> flags(Detail::AddressHashes::IOContext_Flags);

    if ((flags & EIOFlags::DisableCancel) != EIOFlags::None || unk88 == -1 || cancelRequested)
    {
        return;
    }

    cancelRequested = true;

    if (onCancel)
    {
        onCancel();
    }
}
