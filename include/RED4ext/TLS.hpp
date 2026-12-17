#pragma once

#include <cstdint>

#include <RED4ext/Common.hpp>

namespace RED4ext
{
struct TLS
{
    static TLS* Get();

    uint8_t unk00[0x1A9]; // 00
    uint8_t ioPriority;   // 1A9
};

RED4EXT_ASSERT_SIZE(TLS, 0x1AA);
RED4EXT_ASSERT_OFFSET(TLS, ioPriority, 0x1A9);
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/TLS-inl.hpp>
#endif
