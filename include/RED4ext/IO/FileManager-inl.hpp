#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/IO/FileManager.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE RED4ext::FileManager* RED4ext::FileManager::Get()
{
    static UniversalRelocPtr<FileManager*> ptr(Detail::AddressHashes::FileManager_Instance);
    return ptr;
}
