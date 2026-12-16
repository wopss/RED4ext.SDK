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
    if (!pAllocDesc || !pResourceDesc || !ppAllocation)
    {
        return E_INVALIDARG;
    }

    struct CreateResourceParams
    {
        uint32_t variant;
        const D3D12_RESOURCE_DESC* resourceDesc;
        D3D12_RESOURCE_STATES initialResourceState;
        const D3D12_CLEAR_VALUE* optimizedClearValue;
    };

    using func_t =
        HRESULT (*)(void*, const ALLOCATION_DESC*, const CreateResourceParams&, Allocation**, REFIID, void**);
    static const RED4ext::UniversalRelocFunc<func_t> func(
        RED4ext::Detail::AddressHashes::AllocatorPimpl_CreateResource);

    auto allocator = reinterpret_cast<D3D12MA::Allocator*>(this);
    auto pimpl = allocator->m_Pimpl;
    const CreateResourceParams params{.variant = 1,
                                      .resourceDesc = pResourceDesc,
                                      .initialResourceState = InitialResourceState,
                                      .optimizedClearValue = pOptimizedClearValue};

RED4EXT_INLINE HRESULT D3D12MA::Allocator::CreateResource(const ALLOCATION_DESC* pAllocDesc,
                                                          const struct CREATE_RESOURCE_PARAMS& createParams,
                                                          Allocation** ppAllocation,
                                                          REFIID riidResource,
                                                          void** ppvResource)
{
    if (!pAllocDesc || !pResourceDesc || !ppAllocation)
    {
        return E_INVALIDARG;
    }
    
    using func_t =
        HRESULT (*)(void*, const ALLOCATION_DESC*, const struct CREATE_RESOURCE_PARAMS&, Allocation**, REFIID, void**);
    static const RED4ext::UniversalRelocFunc<func_t> func(
        RED4ext::Detail::AddressHashes::AllocatorPimpl_CreateResource);

    auto allocator = reinterpret_cast<D3D12MA::Allocator*>(this);
    auto pimpl = allocator->m_Pimpl;

    return func(pimpl, pAllocDesc, createParams, ppAllocation, riidResource, ppvResource);
}
