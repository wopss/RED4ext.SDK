#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/Scripting/StaticFunctionHandlers.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE uint32_t RED4ext::StaticFunctionHandlers::Register(void* aHandler)
{
    static UniversalRelocPtr<uint32_t> count(Detail::AddressHashes::CBaseFunction_RegisteredHandlerCount);
    static UniversalRelocPtr<void*> handlers(Detail::AddressHashes::CBaseFunction_StaticHandlers);

    const auto index = FirstIndex + (*count.GetAddr())++;
    handlers.GetAddr()[index] = aHandler;

    return index;
}
