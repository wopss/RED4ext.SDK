#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/Scripting/CScriptedDataEnvironment.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/IO/FileManager.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE RED4ext::CScriptedDataEnvironment::CScriptedDataEnvironment()
{
    using func_t = void (*)(CScriptedDataEnvironment*);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptedDataEnvironment_ctor);
    func(this);
}

RED4EXT_INLINE RED4ext::CScriptedDataEnvironment::~CScriptedDataEnvironment()
{
    using func_t = void (*)(CScriptedDataEnvironment*);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptedDataEnvironment_dtor);
    func(this);
}

RED4EXT_INLINE bool RED4ext::CScriptedDataEnvironment::Load(const CString& aPath)
{
    auto file = FileManager::Get()->CreateFileReader(aPath, 1);

    if (!file)
    {
        return false;
    }

    using func_t = bool (*)(CScriptedDataEnvironment*, BaseStream*);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptedDataEnvironment_Load);
    return func(this, file);
}

RED4EXT_INLINE RED4ext::DynArray<RED4ext::IScriptDataObject*> RED4ext::CScriptedDataEnvironment::GetAllObjects(
    bool aDeep) const
{
    DynArray<IScriptDataObject*> definitions;

    using func_t = void (*)(const CScriptedDataEnvironment*, DynArray<IScriptDataObject*>&, bool);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptedDataEnvironment_GetAllObjects);
    func(this, definitions, aDeep);

    return definitions;
}
