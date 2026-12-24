#pragma once

#include <cstdint>
#include <functional>

#include <RED4ext/Common.hpp>
#include <RED4ext/Scripting/CScriptedDataEnvironment.hpp>
#include <RED4ext/Scripting/CScriptingSystem.hpp>
#include <RED4ext/Scripting/ScriptReport.hpp>

namespace RED4ext
{
struct CRTTISystem;

struct CScriptFile
{
    uint32_t hash; // 00
    uint32_t crc;  // 04
    CString path;  // 08
};
RED4EXT_ASSERT_SIZE(CScriptFile, 0x28);
RED4EXT_ASSERT_OFFSET(CScriptFile, hash, 0x00);
RED4EXT_ASSERT_OFFSET(CScriptFile, crc, 0x04);
RED4EXT_ASSERT_OFFSET(CScriptFile, path, 0x08);

struct CScriptDataBinder
{
    using FileResolver = std::function<CScriptFile*(uint32_t)>;

    CScriptDataBinder(CRTTISystem* aRtti, const FileResolver& aFileResolver);

    bool ResolveImports(DynArray<IScriptDataObject*>& aDefinitions, ScriptReport& aReport);
    void ResolveTypeRefs(DynArray<IScriptDataObject*>& aDefinitions);
    bool CreateClass(CScriptedDataClass* aClass, ScriptReport& aReport);
    bool CreateEnum(CScriptedDataEnum* aEnum, ScriptReport& aReport);
    bool CreateBitfield(CScriptedDataBitfield* aBitfield, ScriptReport& aReport);
    bool CreateProperties(CScriptedDataClass* aClass, ScriptReport& aReport);
    bool CreateFunctions(DynArray<IScriptDataObject*>& aDefinitions, ScriptReport& aReport);
    bool CreateFunction(CScriptedDataFunction* aFunc, ScriptReport& aReport);
    void LoadOpcodes(DynArray<IScriptDataObject*>& aDefinitions);
    bool BindScripts(CScriptedDataEnvironment* aBundle, ScriptReport& aReport, bool a4);
    bool BindAllMods(DynArray<ModEnv*>& aModEnvs, CScriptedDataEnvironment* aRootBundle, ScriptReport& aReport);

    CRTTISystem* rtti;         // 00
    FileResolver fileResolver; // 08
};
RED4EXT_ASSERT_SIZE(CScriptDataBinder, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptDataBinder, rtti, 0x00);
RED4EXT_ASSERT_OFFSET(CScriptDataBinder, fileResolver, 0x08);
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/Scripting/CScriptDataBinder-inl.hpp>
#endif
