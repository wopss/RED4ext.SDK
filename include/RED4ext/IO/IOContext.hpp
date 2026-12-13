#pragma once

#include <cstdint>
#include <functional>

#include <RED4ext/Callback.hpp>
#include <RED4ext/Common.hpp>
#include <RED4ext/Memory/Allocators.hpp>

namespace RED4ext
{
enum class EIOFlags : uint32_t
{
    None = 0,
    DisableCancel = 1 << 3,
};

constexpr EIOFlags operator&(EIOFlags aLhs, EIOFlags aRhs) noexcept
{
    return static_cast<EIOFlags>(static_cast<uint32_t>(aLhs) & static_cast<uint32_t>(aRhs));
}

struct IOContext
{
    using AllocatorType = Memory::EngineAllocator;

    /**
     * @brief Requests the cancellation of the pending I/O, unless it already finished or was requested before.
     */
    void RequestCancel();

    std::function<void()> onCancel; // 00
    Callback<void (*)()> unk40;     // 40
    int64_t unk88;                  // 88 - -1 when there is nothing to cancel
    uint8_t unk90[0x96 - 0x90];     // 90
    bool cancelRequested;           // 96
};
RED4EXT_ASSERT_OFFSET(IOContext, onCancel, 0x00);
RED4EXT_ASSERT_OFFSET(IOContext, unk40, 0x40);
RED4EXT_ASSERT_OFFSET(IOContext, unk88, 0x88);
RED4EXT_ASSERT_OFFSET(IOContext, cancelRequested, 0x96);
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/IO/IOContext-inl.hpp>
#endif
