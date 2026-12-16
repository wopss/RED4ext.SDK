#pragma once

#include <RED4ext/Memory/AllocationResult.hpp>
#include <RED4ext/Memory/Pool.hpp>
#include <cstdint>

namespace RED4ext::Memory
{
struct AddressRange
{
    [[nodiscard]] bool Contains(const void* aAddress) const noexcept
    {
        const auto address = reinterpret_cast<uintptr_t>(aAddress);
        return address >= begin && address < end;
    }

    uintptr_t begin; // 00
    uintptr_t end;   // 08
};
RED4EXT_ASSERT_SIZE(AddressRange, 0x10);

struct TLSFAllocator
{
    uint8_t unk00[0x28];        // 00
    AddressRange range;         // 28 - Address range reserved for this allocator
    uint8_t unk38[0xC0 - 0x38]; // 38
};
RED4EXT_ASSERT_SIZE(TLSFAllocator, 0xC0);
RED4EXT_ASSERT_OFFSET(TLSFAllocator, range, 0x28);

struct BigSizeAllocator
{
    uint8_t unk00[0x340]; // 00
};
RED4EXT_ASSERT_SIZE(BigSizeAllocator, 0x340);

struct OOMHandler
{
    uintptr_t* vtbl;        // 00
    void* lock;             // 08
    PoolRegistry* registry; // 10
};
RED4EXT_ASSERT_SIZE(OOMHandler, 0x18);

// Thanks @expired6978 for decoding this struct.
struct Vault
{
    static Vault* Get();

    void Free(AllocationResult& aAllocation);

    uint32_t threadIds[64];              // 0000 - Owner thread of each slab cache
    uint8_t slabCaches[64][0x300];       // 0100 - Per-thread caches of the slab allocator
    uint8_t unkC100[0xC900 - 0xC100];    // C100
    AddressRange slabRange;              // C900 - Address range reserved for the slab allocator
    uint8_t unkC910[0xCD80 - 0xC910];    // C910
    TLSFAllocator tlsfAllocator;         // CD80
    BigSizeAllocator bigSizeAllocator;   // CE40
    PoolRegistry poolRegistry;           // D180
    uint8_t unk1C188[0x275F8 - 0x1C188]; // 1C188
    OOMHandler defaultOomHandler;        // 275F8
};
RED4EXT_ASSERT_OFFSET(Vault, slabCaches, 0x100);
RED4EXT_ASSERT_OFFSET(Vault, slabRange, 0xC900);
RED4EXT_ASSERT_OFFSET(Vault, tlsfAllocator, 0xCD80);
RED4EXT_ASSERT_OFFSET(Vault, bigSizeAllocator, 0xCE40);
RED4EXT_ASSERT_OFFSET(Vault, poolRegistry, 0xD180);
RED4EXT_ASSERT_OFFSET(Vault, defaultOomHandler, 0x275F8);
} // namespace RED4ext::Memory

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/Memory/Vault-inl.hpp>
#endif
