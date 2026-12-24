#pragma once

#include <cstdint>

#include <RED4ext/CString.hpp>
#include <RED4ext/Common.hpp>
#include <RED4ext/Containers/DynArray.hpp>
#include <RED4ext/Scripting/CScriptedDataEnvironment.hpp>

namespace RED4ext
{
struct ModEnv
{2
    CString blobPath;              // 00
    CString modDir;                // 20
    DynArray<uint32_t> unk40;      // 40
    uint8_t unk50;                 // 50
    void* unk58;                   // 58
    uint8_t unk60;                 // 60
    void* unk68;                   // 68
    CScriptedDataEnvironment* env; // 70
    DynArray<uint64_t> unk78;      // 78
};
RED4EXT_ASSERT_SIZE(ModEnv, 0x88);
RED4EXT_ASSERT_OFFSET(ModEnv, blobPath, 0x00);
RED4EXT_ASSERT_OFFSET(ModEnv, modDir, 0x20);
RED4EXT_ASSERT_OFFSET(ModEnv, env, 0x70);
} // namespace RED4ext
