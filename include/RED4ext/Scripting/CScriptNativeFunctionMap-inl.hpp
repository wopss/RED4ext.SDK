#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/Scripting/CScriptNativeFunctionMap.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE uint32_t RED4ext::CScriptNativeFunctionMap::RegisterGlobal(void* aHandler)
{
    static UniversalRelocPtr<uint32_t> nextFunctionIndex(
        Detail::AddressHashes::CScriptNativeFunctionMap_NextFunctionIndex);
    static UniversalRelocPtr<void*> nativeGlobals(Detail::AddressHashes::CScriptNativeFunctionMap_NativeGlobals);

    const auto index = FirstGlobalIndex + (*nextFunctionIndex.GetAddr())++;
    nativeGlobals.GetAddr()[index] = aHandler;

    return index;
}
