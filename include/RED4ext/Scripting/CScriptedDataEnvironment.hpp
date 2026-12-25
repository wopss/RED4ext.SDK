#pragma once

#include <cstdint>

#include <RED4ext/CName.hpp>
#include <RED4ext/CString.hpp>
#include <RED4ext/Common.hpp>
#include <RED4ext/Containers/DynArray.hpp>
#include <RED4ext/HashMap.hpp>
#include <RED4ext/Map.hpp>
#include <RED4ext/Memory/Allocators.hpp>
#include <RED4ext/Mutex.hpp>
#include <RED4ext/RTTITypes.hpp>
#include <RED4ext/SharedSpinLock.hpp>

namespace RED4ext
{
struct CBaseFunction;

struct IScriptDataObject
{
    enum class EMetaType : uint8_t
    {
        Type = 0,
        Class,
        NamedValue, // Values from Enums and Bitfields
        Enum,
        Bitfield,
        Function,
        Parameter,
        LocalVar,
        Property,
        SourceFile,
    };

    enum class EVisibility : uint8_t
    {
        Public = 0,
        Protected,
        Private,
    };

    struct Flags
    {
        uint8_t isImported : 1; // 00
        uint8_t isMod : 1;      // 01
        uint8_t hasUnk30 : 1;   // 02
        uint8_t isResolved : 1; // 03
        uint8_t b04 : 1;        // 04
        uint8_t b05 : 1;        // 05
        uint8_t b06 : 1;        // 06
        uint8_t b07 : 1;        // 07
    };
    RED4EXT_ASSERT_SIZE(Flags, 0x1);

    virtual Memory::IAllocator* GetAllocator() = 0; // 00
    virtual ~IScriptDataObject() = 0;               // 08
    virtual EMetaType GetMetaType() = 0;            // 10
    virtual EVisibility GetVisibility() = 0;        // 18
    virtual IScriptDataObject* GetBase() = 0;       // 20
    virtual CName GetName() = 0;                    // 28
    virtual bool IsImported() = 0;                  // 30

    CName name;                 // 08
    uint32_t unk10;             // 10
    uint8_t unk14;              // 14
    uint8_t unk15[0x18 - 0x15]; // 15
    uint64_t unk18;             // 18
    Flags flags;                // 20
    uint8_t unk21[0x28 - 0x21]; // 21
    CName modName;              // 28
    DynArray<CName> unk30;      // 30
};
RED4EXT_ASSERT_SIZE(IScriptDataObject, 0x40);
RED4EXT_ASSERT_OFFSET(IScriptDataObject, name, 0x08);
RED4EXT_ASSERT_OFFSET(IScriptDataObject, flags, 0x20);
RED4EXT_ASSERT_OFFSET(IScriptDataObject, modName, 0x28);

struct CScriptedDataFileInfo : IScriptDataObject
{
    uint32_t crc;               // 40
    uint32_t index;             // 44
    uint32_t hash;              // 48 - Murmur3 of path
    uint8_t unk4C[0x50 - 0x4C]; // 4C
    CString path;               // 50
};
RED4EXT_ASSERT_SIZE(CScriptedDataFileInfo, 0x70);
RED4EXT_ASSERT_OFFSET(CScriptedDataFileInfo, crc, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataFileInfo, index, 0x44);
RED4EXT_ASSERT_OFFSET(CScriptedDataFileInfo, hash, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataFileInfo, path, 0x50);

struct CScriptedDataTypeRef : IScriptDataObject
{
    enum class EType : uint8_t
    {
        Primitive = 0,
        Class, // Class/Enum/Bitfield
        StrongHandle,
        WeakHandle,
        DynArray,
        StaticArray,
        ScriptRef,
    };

    rtti::IType* rttiType;        // 40
    IScriptDataObject* innerType; // 48
    int32_t arraySize;            // 50
    EType type;                   // 54
};
RED4EXT_ASSERT_SIZE(CScriptedDataTypeRef, 0x58);
RED4EXT_ASSERT_OFFSET(CScriptedDataTypeRef, rttiType, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataTypeRef, innerType, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataTypeRef, arraySize, 0x50);
RED4EXT_ASSERT_OFFSET(CScriptedDataTypeRef, type, 0x54);

struct CScriptedDataProperty : IScriptDataObject
{
    struct Flags
    {
        uint16_t isImported : 1;   // 00
        uint16_t isEditable : 1;   // 01
        uint16_t b02 : 1;          // 02
        uint16_t b03 : 1;          // 03
        uint16_t b04 : 1;          // 04
        uint16_t b05 : 1;          // 05
        uint16_t b06 : 1;          // 06
        uint16_t b07 : 1;          // 07
        uint16_t isPersistent : 1; // 08
        uint16_t b09 : 1;          // 09
        uint16_t b10 : 1;          // 0A
        uint16_t b11 : 1;          // 0B
        uint16_t b12 : 1;          // 0C
        uint16_t b13 : 1;          // 0D
        uint16_t b14 : 1;          // 0E
        uint16_t b15 : 1;          // 0F
    };
    RED4EXT_ASSERT_SIZE(Flags, 0x2);

    CProperty* rttiProp;                // 40
    IScriptDataObject* parent;          // 48
    Flags flags;                        // 50
    uint8_t unk52[0x58 - 0x52];         // 52
    Map<CString, CString> defaults;     // 58
    EVisibility visibility;             // 80
    uint8_t unk81;                      // 81
    uint8_t unk82[0x88 - 0x82];         // 82
    HashMap<CName, CString> attributes; // 88
    CScriptedDataTypeRef* type;         // B8
    uint8_t unkC0;                      // C0
    uint8_t unkC1[0xC8 - 0xC1];         // C1
};
RED4EXT_ASSERT_SIZE(CScriptedDataProperty, 0xC8);
RED4EXT_ASSERT_OFFSET(CScriptedDataProperty, rttiProp, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataProperty, parent, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataProperty, flags, 0x50);
RED4EXT_ASSERT_OFFSET(CScriptedDataProperty, defaults, 0x58);
RED4EXT_ASSERT_OFFSET(CScriptedDataProperty, visibility, 0x80);
RED4EXT_ASSERT_OFFSET(CScriptedDataProperty, attributes, 0x88);
RED4EXT_ASSERT_OFFSET(CScriptedDataProperty, type, 0xB8);

struct CScriptedDataClass;
struct CScriptedDataFunction;

struct CScriptedDataFunctionParam : IScriptDataObject
{
    struct Flags
    {
        uint8_t isOptional : 1;     // 00
        uint8_t isOut : 1;          // 01
        uint8_t isShortCircuit : 1; // 02 - Got from redscript
        uint8_t isConst : 1;        // 03
    };
    RED4EXT_ASSERT_SIZE(Flags, 0x1);

    CProperty* rttiProp;             // 40
    CScriptedDataFunction* function; // 48
    CScriptedDataTypeRef* type;      // 50
    Flags flags;                     // 58
    uint8_t unk59[0x60 - 0x59];      // 59
};
RED4EXT_ASSERT_SIZE(CScriptedDataFunctionParam, 0x60);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionParam, rttiProp, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionParam, function, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionParam, type, 0x50);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionParam, flags, 0x58);

struct CScriptedDataFunctionLocal : IScriptDataObject
{
    struct Flags
    {
        uint8_t isConst : 1; // 00
        uint8_t b01 : 1;     // 01
    };
    RED4EXT_ASSERT_SIZE(Flags, 0x1);

    CProperty* rttiProp;             // 40
    CScriptedDataFunction* function; // 48
    CScriptedDataTypeRef* type;      // 50
    Flags flags;                     // 58
    uint8_t unk59[0x60 - 0x59];      // 59
};
RED4EXT_ASSERT_SIZE(CScriptedDataFunctionLocal, 0x60);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionLocal, rttiProp, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionLocal, function, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionLocal, type, 0x50);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunctionLocal, flags, 0x58);

struct CScriptedDataFunction : IScriptDataObject
{
    struct ReturnValue
    {
        CScriptedDataTypeRef* type; // 00
        bool isConst;               // 08
        uint8_t unk09[0x10 - 0x09]; // 09
    };
    RED4EXT_ASSERT_SIZE(ReturnValue, 0x10);
    RED4EXT_ASSERT_OFFSET(ReturnValue, type, 0x00);
    RED4EXT_ASSERT_OFFSET(ReturnValue, isConst, 0x08);

    struct Flags
    {
        uint32_t isStatic : 1;     // 00
        uint32_t isExec : 1;       // 01
        uint32_t isTimer : 1;      // 02
        uint32_t isFinal : 1;      // 03
        uint32_t isNative : 1;     // 04
        uint32_t b05 : 1;          // 05
        uint32_t b06 : 1;          // 06
        uint32_t isEvent : 1;      // 07
        uint32_t b08 : 1;          // 08
        uint32_t b09 : 1;          // 09
        uint32_t b10 : 1;          // 0A
        uint32_t b11 : 1;          // 0B - Modded?
        uint32_t b12 : 1;          // 0C - Annotated?
        uint32_t b13 : 1;          // 0D
        uint32_t b14 : 1;          // 0E
        uint32_t isConst : 1;      // 0F
        uint32_t isThreadsafe : 1; // 10
        uint32_t isScripted : 1;   // 11
    };
    RED4EXT_ASSERT_SIZE(Flags, 0x4);

    CBaseFunction* rttiFunc;                         // 40
    CScriptedDataClass* parent;                      // 48
    CName shortName;                                 // 50
    DynArray<CScriptedDataFunctionParam*> params;    // 58
    DynArray<CScriptedDataFunctionLocal*> localVars; // 68
    HashMap<CName, CString> attributes;              // 78
    CName annotClassName;                            // A8
    CName annotFunctionName;                         // B0
    ReturnValue returnValue;                         // B8
    CScriptedDataFunction* annotFunction;            // C8
    CScriptedDataClass* annotClass;                  // D0
    CScriptedDataFunction* unkD8;                    // D8
    DynArray<CName> overriddenNames;                 // E0
    CScriptedDataFunction* overridden;               // F0
    Flags flags;                                     // F8
    DynArray<uint64_t> unk100;                       // 100
    DynArray<uint64_t> unk110;                       // 110
    CName operatorName;                              // 120
    uint8_t castValue;                               // 128
    EVisibility visibility;                          // 129
    uint8_t unk12A[0x130 - 0x12A];                   // 12A
    DynArray<uint8_t> code;                          // 130
    CScriptedDataFileInfo* sourceFile;               // 140
    uint32_t sourceLine;                             // 148
    uint8_t isOverride;                              // 14C
    uint8_t unk14D[0x150 - 0x14D];                   // 14D
};
RED4EXT_ASSERT_SIZE(CScriptedDataFunction, 0x150);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, rttiFunc, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, parent, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, shortName, 0x50);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, params, 0x58);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, localVars, 0x68);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, attributes, 0x78);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, annotClassName, 0xA8);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, annotFunctionName, 0xB0);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, returnValue, 0xB8);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, annotFunction, 0xC8);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, annotClass, 0xD0);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, overriddenNames, 0xE0);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, overridden, 0xF0);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, flags, 0xF8);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, operatorName, 0x120);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, castValue, 0x128);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, visibility, 0x129);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, code, 0x130);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, sourceFile, 0x140);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, sourceLine, 0x148);
RED4EXT_ASSERT_OFFSET(CScriptedDataFunction, isOverride, 0x14C);

struct CScriptedDataClass : IScriptDataObject
{
    struct Flags
    {
        uint8_t isNative : 1;     // 00
        uint8_t isImportOnly : 1; // 01
        uint8_t isAbstract : 1;   // 02
        uint8_t isFinal : 1;      // 03
        uint8_t isStruct : 1;     // 04
    };
    RED4EXT_ASSERT_SIZE(Flags, 0x1);

    CClass* rttiClass;                           // 40
    CScriptedDataClass* parent;                  // 48
    DynArray<CScriptedDataProperty*> properties; // 50
    DynArray<CScriptedDataProperty*> overrides;  // 60
    DynArray<CName> unk70;                       // 70
    DynArray<CScriptedDataFunction*> unk80;      // 80
    DynArray<CScriptedDataFunction*> functions;  // 90
    HashMap<CName, CString> attributes;          // A0
    EVisibility visibility;                      // D0
    Flags flags;                                 // D1
    uint8_t unkD2[0xD8 - 0xD2];                  // D2
};
RED4EXT_ASSERT_SIZE(CScriptedDataClass, 0xD8);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, rttiClass, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, parent, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, properties, 0x50);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, overrides, 0x60);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, functions, 0x90);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, attributes, 0xA0);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, visibility, 0xD0);
RED4EXT_ASSERT_OFFSET(CScriptedDataClass, flags, 0xD1);

struct CScriptedDataNamedValue : IScriptDataObject
{
    int64_t rttiValue;          // 40
    IScriptDataObject* parent;  // 48
    int64_t value;              // 50
    bool isNative;              // 58
    uint8_t unk59[0x60 - 0x59]; // 59
};
RED4EXT_ASSERT_SIZE(CScriptedDataNamedValue, 0x60);
RED4EXT_ASSERT_OFFSET(CScriptedDataNamedValue, rttiValue, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataNamedValue, parent, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataNamedValue, value, 0x50);
RED4EXT_ASSERT_OFFSET(CScriptedDataNamedValue, isNative, 0x58);
RED4EXT_ASSERT_OFFSET(CScriptedDataNamedValue, unk59, 0x59);

struct CScriptedDataEnum : IScriptDataObject
{
    CEnum* rttiEnum;                           // 40
    DynArray<CScriptedDataNamedValue*> values; // 48
    DynArray<uint64_t> unk58;                  // 58
    uint8_t size;                              // 68
    bool isNative;                             // 69
    EVisibility visibility;                    // 6A
    uint8_t unk6B[0x70 - 0x6B];                // 6B
};
RED4EXT_ASSERT_SIZE(CScriptedDataEnum, 0x70);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnum, rttiEnum, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnum, values, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnum, size, 0x68);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnum, isNative, 0x69);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnum, visibility, 0x6A);

struct CScriptedDataBitfield : IScriptDataObject
{
    CBitfield* rttiBitfield;                      // 40
    DynArray<CScriptedDataNamedValue*> constants; // 48
    uint8_t size;                                 // 58
    bool isNative;                                // 59
    EVisibility visibility;                       // 5A
    uint8_t unk5B[0x60 - 0x5B];                   // 5B
};
RED4EXT_ASSERT_SIZE(CScriptedDataBitfield, 0x60);
RED4EXT_ASSERT_OFFSET(CScriptedDataBitfield, rttiBitfield, 0x40);
RED4EXT_ASSERT_OFFSET(CScriptedDataBitfield, constants, 0x48);
RED4EXT_ASSERT_OFFSET(CScriptedDataBitfield, size, 0x58);
RED4EXT_ASSERT_OFFSET(CScriptedDataBitfield, isNative, 0x59);
RED4EXT_ASSERT_OFFSET(CScriptedDataBitfield, visibility, 0x5A);

struct CScriptedDataEnvironment;

struct CScriptedDataEnvironmentRef
{
    CScriptedDataEnvironment* env; // 00
    bool isOwned;                  // 08 - Owned env is freed in dtor
    uint8_t unk09[0x10 - 0x09];    // 09
};
RED4EXT_ASSERT_SIZE(CScriptedDataEnvironmentRef, 0x10);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironmentRef, env, 0x0);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironmentRef, isOwned, 0x8);

struct CScriptedDataEnvironment
{
    CScriptedDataEnvironment();
    ~CScriptedDataEnvironment();

    bool Load(const CString& aPath);
    [[nodiscard]] DynArray<IScriptDataObject*> GetAllObjects(bool aDeep = false) const;

    uint8_t unk00[0x08 - 0x00];                             // 000
    HashMap<CName, IScriptDataObject*> definitionsByName;   // 008
    HashMap<CName, CScriptedDataFunction*> functionsByName; // 038
    HashMap<CName, CScriptedDataTypeRef*> typesByName;      // 068
    DynArray<CScriptedDataFileInfo*> files;                 // 098
    DynArray<CScriptedDataFunction*> globals;               // 0A8
    DynArray<CScriptedDataEnum*> enums;                     // 0B8
    DynArray<CScriptedDataBitfield*> bitfields;             // 0C8
    DynArray<CScriptedDataClass*> classes;                  // 0D8
    DynArray<CScriptedDataTypeRef*> types;                  // 0E8
    DynArray<CString> strings;                              // 0F8
    HashMap<CString, uint32_t> stringIndices;               // 108
    SharedSpinLock typesLock;                               // 138
    uint8_t unk139[0x140 - 0x139];                          // 139
    Mutex stringMutex;                                      // 140
    DynArray<CString> filePaths;                            // 168
    uint32_t unk178;                                        // 178
    uint8_t unk17C[0x180 - 0x17C];                          // 17C
    CScriptedDataEnvironment* baseEnv;                      // 180 - Set by CScriptingSystem
    DynArray<CScriptedDataEnvironmentRef*> dependencies;    // 188 - Set by CScriptingSystem
    DynArray<CName> extraTypes;                             // 198
    CString unk1A8;                                         // 1A8
    uint32_t envIndex;                                      // 1C8 - Set by CScriptingSystem)
    uint8_t unk1CC[0x1D0 - 0x1CC];                          // 1CC
    DynArray<CScriptedDataProperty*> extraProperties;       // 1D0
    DynArray<uint64_t> unk1E0;                              // 1E0
    uint8_t isScriptMod;                                    // 1F0 - Enables blacklisted functions check
    uint8_t hasBlacklistedFunctions;                        // 1F1 - Set if any blacklisted function found
    uint8_t unk1F2[0x1F8 - 0x1F2];                          // 1F2
};
RED4EXT_ASSERT_SIZE(CScriptedDataEnvironment, 0x1F8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, definitionsByName, 0x8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, functionsByName, 0x38);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, typesByName, 0x068);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, files, 0x98);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, globals, 0xA8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, enums, 0xB8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, bitfields, 0xC8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, classes, 0xD8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, types, 0xE8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, strings, 0xF8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, stringIndices, 0x108);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, typesLock, 0x138);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, stringMutex, 0x140);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, filePaths, 0x168);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, baseEnv, 0x180);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, dependencies, 0x188);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, extraTypes, 0x198);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, envIndex, 0x1C8);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, extraProperties, 0x1D0);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, isScriptMod, 0x1F0);
RED4EXT_ASSERT_OFFSET(CScriptedDataEnvironment, hasBlacklistedFunctions, 0x1F1);
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/Scripting/CScriptedDataEnvironment-inl.hpp>
#endif
