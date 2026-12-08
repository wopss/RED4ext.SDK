#pragma once

#include <cstdint>

#include <RED4ext/Common.hpp>

namespace RED4ext
{
struct IOContext
{
    /**
     * @brief Requests the cancellation of the pending I/O, unless it already finished or was requested before.
     */
    void RequestCancel();

    uint8_t unk00[0x38];        // 00
    void* operation;            // 38 - Notified through its vtable slot 0x10 when a cancel is requested
    uint8_t unk40[0x88 - 0x40]; // 40
    int64_t unk88;              // 88 - -1 when there is nothing to cancel
    uint8_t unk90[0x96 - 0x90]; // 90
    bool cancelRequested;       // 96
};
RED4EXT_ASSERT_OFFSET(IOContext, operation, 0x38);
RED4EXT_ASSERT_OFFSET(IOContext, unk88, 0x88);
RED4EXT_ASSERT_OFFSET(IOContext, cancelRequested, 0x96);
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/IO/IOContext-inl.hpp>
#endif
