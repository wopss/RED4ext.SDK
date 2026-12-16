#pragma once

#include <cstdint>

#include <RED4ext/Common.hpp>

namespace RED4ext
{
struct StaticFunctionHandlers
{
    static constexpr uint32_t FirstIndex = 255;

    /**
     * @brief Registers the native handler of a static function.
     * @param aHandler The handler.
     * @return The registration index of the handler.
     */
    static uint32_t Register(void* aHandler);
};
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/Scripting/StaticFunctionHandlers-inl.hpp>
#endif
