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
    if (slabRange.Contains(aAllocation.memory))
    {
        using SlabFree_t = void (*)(Vault*, AllocationResult&);
        static UniversalRelocFunc<SlabFree_t> slabFree(Detail::AddressHashes::Memory_SlabAllocator_Free);
        slabFree(this, aAllocation);
    }
    else if (tlsfAllocator.range.Contains(aAllocation.memory))
    {
        using TLSFFree_t = void (*)(TLSFAllocator*, AllocationResult&);
        static UniversalRelocFunc<TLSFFree_t> tlsfFree(Detail::AddressHashes::Memory_TLSFAllocator_Free);
        tlsfFree(&tlsfAllocator, aAllocation);
    }
    else
    {
        using BigSizeFree_t = void (*)(BigSizeAllocator*, AllocationResult&);
        static UniversalRelocFunc<BigSizeFree_t> bigSizeFree(Detail::AddressHashes::Memory_BigSizeAllocator_Free);
        bigSizeFree(&bigSizeAllocator, aAllocation);
    }
}
