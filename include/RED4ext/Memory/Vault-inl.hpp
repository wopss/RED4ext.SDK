#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/Memory/Vault.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE RED4ext::Memory::Vault* RED4ext::Memory::Vault::Get()
{
    static UniversalRelocPtr<Vault*> ptr(Detail::AddressHashes::Memory_Vault);
    return reinterpret_cast<Vault*>(ptr.GetAddr());
}

RED4EXT_INLINE void RED4ext::Memory::Vault::Free(AllocationResult& aAllocation)
{
    using SlabFree_t = void (*)(Vault*, AllocationResult&);
    using TLSFFree_t = void (*)(TLSFAllocator*, AllocationResult&);
    using BigSizeFree_t = void (*)(BigSizeAllocator*, AllocationResult&);

    static UniversalRelocFunc<SlabFree_t> slabFree(Detail::AddressHashes::Memory_SlabAllocator_Free);
    static UniversalRelocFunc<TLSFFree_t> tlsfFree(Detail::AddressHashes::Memory_TLSFAllocator_Free);
    static UniversalRelocFunc<BigSizeFree_t> bigSizeFree(Detail::AddressHashes::Memory_BigSizeAllocator_Free);

    if (slabRange.Contains(aAllocation.memory))
    {
        slabFree(this, aAllocation);
    }
    else if (tlsfAllocator.range.Contains(aAllocation.memory))
    {
        tlsfFree(&tlsfAllocator, aAllocation);
    }
    else
    {
        bigSizeFree(&bigSizeAllocator, aAllocation);
    }
}
