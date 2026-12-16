#pragma once

#include <cstdint>

#include <RED4ext/Common.hpp>

namespace RED4ext
{
struct CScriptNativeFunctionMap
{
    static constexpr uint32_t FirstGlobalIndex = 255;

    /**
     * @brief Registers the native handler of a global or a static class function.
     * @param aHandler The handler.
     * @return The registration index of the handler.
     */
    static uint32_t RegisterGlobal(void* aHandler);
};
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/Scripting/CScriptNativeFunctionMap-inl.hpp>
#endif
