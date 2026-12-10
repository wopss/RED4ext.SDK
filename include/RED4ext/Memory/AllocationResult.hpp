#pragma once

#include <cstddef>

#include <RED4ext/Common.hpp>

namespace RED4ext::Memory
{
struct AllocationResult
{
    void* memory;
    size_t size;
};
RED4EXT_ASSERT_SIZE(AllocationResult, 0x10);
} // namespace RED4ext::Memory
