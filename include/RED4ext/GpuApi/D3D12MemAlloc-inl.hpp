#pragma once

#ifdef RED4EXT_STATIC_LIB
#include <D3D12MemAlloc.h>
#endif

#include <RED4ext/Common.hpp>
#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

#include <Windows.h>

RED4EXT_INLINE HRESULT D3D12MA::Allocator::CreateResource(const ALLOCATION_DESC* pAllocDesc,
                                                          const D3D12_RESOURCE_DESC* pResourceDesc,
                                                          D3D12_RESOURCE_STATES InitialResourceState,
                                                          const D3D12_CLEAR_VALUE* pOptimizedClearValue,
                                                          Allocation** ppAllocation, REFIID riidResource,
                                                          void** ppvResource)
{
    // Since patch 2.51 this is inlined by the game, only the implementation behind it is left.
    struct CreateResourceParams
    {
        uint32_t variant;                              // 00 - 1 = resource desc with an initial state
        const D3D12_RESOURCE_DESC* pResourceDesc;      // 08
        D3D12_RESOURCE_STATES initialResourceState;    // 10
        const D3D12_CLEAR_VALUE* pOptimizedClearValue; // 18
    };

    using func_t =
        HRESULT (*)(AllocatorPimpl*, const ALLOCATION_DESC*, const CreateResourceParams*, Allocation**, REFIID, void**);
    static const RED4ext::UniversalRelocFunc<func_t> func(
        RED4ext::Detail::AddressHashes::AllocatorPimpl_CreateResource);

    if (!pAllocDesc || !pResourceDesc || !ppAllocation)
    {
        return E_INVALIDARG;
    }

    CreateResourceParams params{1, pResourceDesc, InitialResourceState, pOptimizedClearValue};
    return func(m_Pimpl, pAllocDesc, &params, ppAllocation, riidResource, ppvResource);
}
