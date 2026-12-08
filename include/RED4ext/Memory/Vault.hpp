#pragma once

#include <RED4ext/Memory/Pool.hpp>
#include <cstdint>

namespace RED4ext::Memory
{
// Thanks @expired6978 for decoding this struct.
struct Vault
{
    static Vault* Get();

    uint32_t threadIds[64];                  // 0000 - Owner thread of each per-thread cache
    uint8_t threadCaches[64][0x300];         // 0100 - Per-thread small block caches
    uint8_t unkC100[0xC900 - 0xC100];        // C100
    uintptr_t smallBlocksBegin;              // C900 - Address range served by the small block allocator
    uintptr_t smallBlocksEnd;                // C908
    uint8_t unkC910[0xCD80 - 0xC910];        // C910
    uint8_t mediumAllocator[0x28];           // CD80 - Medium block allocator, continues until CE40
    uintptr_t mediumBlocksBegin;             // CDA8 - Address range served by the medium block allocator
    uintptr_t mediumBlocksEnd;               // CDB0
    uint8_t unkCDB8[0xCE40 - 0xCDB8];        // CDB8 - Rest of the medium block allocator, its lock is at CE00
    uint8_t largeAllocator[0xD180 - 0xCE40]; // CE40 - Large block allocator
    PoolRegistry poolRegistry;               // D180
};
RED4EXT_ASSERT_SIZE(Vault, 0x1C188);
RED4EXT_ASSERT_OFFSET(Vault, threadCaches, 0x100);
RED4EXT_ASSERT_OFFSET(Vault, smallBlocksBegin, 0xC900);
RED4EXT_ASSERT_OFFSET(Vault, mediumBlocksBegin, 0xCDA8);
RED4EXT_ASSERT_OFFSET(Vault, largeAllocator, 0xCE40);
RED4EXT_ASSERT_OFFSET(Vault, poolRegistry, 0xD180);
} // namespace RED4ext::Memory

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/Memory/Vault-inl.hpp>
#endif
