#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/Scripting/CScriptDataBinder.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE RED4ext::CScriptDataBinder::CScriptDataBinder(CRTTISystem* aRtti, const FileResolver& aFileResolver)
    : rtti(aRtti)
    , fileResolver(aFileResolver)
{
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::ResolveImports(DynArray<IScriptDataObject*>& aDefinitions,
                                                               ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, DynArray<IScriptDataObject*>&, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_ResolveImports);
    return func(this, aDefinitions, aReport);
}

RED4EXT_INLINE void RED4ext::CScriptDataBinder::ResolveTypeRefs(DynArray<IScriptDataObject*>& aDefinitions)
{
    using func_t = void (*)(CScriptDataBinder*, DynArray<IScriptDataObject*>&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_ResolveTypeRefs);
    func(this, aDefinitions);
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::CreateClass(CScriptedDataClass* aClass, ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, CScriptedDataClass*, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_CreateClass);
    return func(this, aClass, aReport);
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::CreateEnum(CScriptedDataEnum* aEnum, ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, CScriptedDataEnum*, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_CreateEnum);
    return func(this, aEnum, aReport);
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::CreateBitfield(CScriptedDataBitfield* aBitfield, ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, CScriptedDataBitfield*, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_CreateBitfield);
    return func(this, aBitfield, aReport);
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::CreateProperties(CScriptedDataClass* aClass, ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, CScriptedDataClass*, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_CreateProperties);
    return func(this, aClass, aReport);
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::CreateFunctions(DynArray<IScriptDataObject*>& aDefinitions,
                                                                ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, DynArray<IScriptDataObject*>&, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_CreateFunctions);
    return func(this, aDefinitions, aReport);
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::CreateFunction(CScriptedDataFunction* aFunc, ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, CScriptedDataFunction*, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_CreateFunction);
    return func(this, aFunc, aReport);
}

RED4EXT_INLINE void RED4ext::CScriptDataBinder::LoadOpcodes(DynArray<IScriptDataObject*>& aDefinitions)
{
    using func_t = void (*)(CScriptDataBinder*, IScriptDataObject*);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_LoadOpcodes);

    for (const auto definition : aDefinitions)
    {
        if (definition->GetMetaType() == IScriptDataObject::EMetaType::Function)
        {
            func(this, definition);
        }
    }
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::BindScripts(CScriptedDataEnvironment* aBundle, ScriptReport& aReport,
                                                            bool a4)
{
    using func_t = bool (*)(CScriptDataBinder*, CScriptedDataEnvironment*, ScriptReport&, bool);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_BindScripts);
    return func(this, aBundle, aReport, a4);
}

RED4EXT_INLINE bool RED4ext::CScriptDataBinder::BindAllMods(DynArray<ModEnv*>& aModEnvs,
                                                            CScriptedDataEnvironment* aRootBundle,
                                                            ScriptReport& aReport)
{
    using func_t = bool (*)(CScriptDataBinder*, DynArray<ModEnv*>&, CScriptedDataEnvironment*, ScriptReport&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::CScriptDataBinder_BindAllMods);
    return func(this, aModEnvs, aRootBundle, aReport);
}
