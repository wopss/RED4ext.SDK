#pragma once

#include <cstdint>

#include <RED4ext/CString.hpp>
#include <RED4ext/Common.hpp>
#include <RED4ext/Containers/DynArray.hpp>
#include <RED4ext/ResourcePath.hpp>
#include <RED4ext/SpinLock.hpp>

namespace RED4ext
{
struct Archive
{
    void* instance;      // 00
    int32_t asyncHandle; // 08
    CString path;        // 10
    uint8_t unk30[0x20]; // 30 - Used by LoadEntireArchiveIntoMemory()
};
RED4EXT_ASSERT_SIZE(Archive, 0x50);
RED4EXT_ASSERT_OFFSET(Archive, path, 0x10);

enum class ArchiveScope : uint32_t
{
    Invalid = 0,
    Content = 1,    // archive\pc\content
    DLC = 2,        // archive\pc\ep1
    PatchBase = 4,  // archive\pc\patch (basegame_*, audio_*, lang_*)
    PatchExtra = 5, // archive\pc\patch (patch_*)
    Mod = 6,        // archive\pc\mod + mods\*\archives + mod.io
};

struct ArchiveGroup
{
    DynArray<Archive> archives; // 00
    CString basePath;           // 10
    ArchiveScope scope;         // 30
};
RED4EXT_ASSERT_SIZE(ArchiveGroup, 0x38);
RED4EXT_ASSERT_OFFSET(ArchiveGroup, archives, 0x00);
RED4EXT_ASSERT_OFFSET(ArchiveGroup, basePath, 0x10);

struct ResourceDepot
{
    virtual Memory::IAllocator* GetAllocator() = 0;
    virtual ~ResourceDepot() = 0;
    virtual void* RequestResource(void* aHandle, ResourcePath aPath, int32_t* aContext) = 0;
    virtual bool ResourceExists(ResourcePath aPath) = 0;

    static ResourceDepot* Get();

    uint64_t unk08;                // 08
    DynArray<ArchiveGroup> groups; // 10
    int32_t groupsFlags;           // 20 - Sorting state of groups (bit 0 set = needs sort)
    DynArray<void*> unk28;         // 28
    DynArray<void*> unk38;         // 38
    DynArray<void*> unk48;         // 48
    DynArray<void*> unk58;         // 58
    CString rootPath;              // 68 - Data root path
    CString modsListPath;          // 88 - <root>\modded\mods.json
    bool hasModArchives;           // A8 - True when modded\mods.json exists
    DynArray<void*> unkB0;         // B0 - Elements of size 0x140
    SpinLock lock;                 // C0
};
RED4EXT_ASSERT_SIZE(ResourceDepot, 0xC8);
RED4EXT_ASSERT_OFFSET(ResourceDepot, groups, 0x10);
RED4EXT_ASSERT_OFFSET(ResourceDepot, groupsFlags, 0x20);
RED4EXT_ASSERT_OFFSET(ResourceDepot, rootPath, 0x68);
RED4EXT_ASSERT_OFFSET(ResourceDepot, modsListPath, 0x88);
RED4EXT_ASSERT_OFFSET(ResourceDepot, hasModArchives, 0xA8);
RED4EXT_ASSERT_OFFSET(ResourceDepot, lock, 0xC0);
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/ResourceDepot-inl.hpp>
#endif
