#pragma once

#include <RED4ext/Common.hpp>
#include <RED4ext/Rendering/RenderObject.hpp>
#include <RED4ext/Scripting/Natives/Generated/rend/Chunk.hpp>
#include <RED4ext/Scripting/Natives/Vector4.hpp>

#include <cstdint>

namespace RED4ext
{
struct IRenderResource : IRenderObject
{
    using AllocatorType = Memory::RenderResourcesAllocator;

    virtual Memory::IAllocator* GetAllocator() override
    {
        return AllocatorType::Get();
    }

    virtual ~IRenderResource() = default;
    virtual CName GetResourceName() = 0;
    virtual char** sub_20() = 0;
    virtual int32_t sub_28() = 0;
};
RED4EXT_ASSERT_SIZE(IRenderResource, 0x10);

struct CRenderMesh : IRenderResource
{
    Vector4 quantizationScale;    // 10
    Vector4 quantizationBias;     // 20
    uint32_t vertexBufferID;      // 30 - GpuApi buffer ID
    uint32_t indexBufferID;       // 34
    uint8_t unk38[0xa0 - 0x38];   // 38
    DynArray<rend::Chunk> chunks; // A0
    uint8_t unkB0[0x160 - 0xb0];  // B0
};
RED4EXT_ASSERT_SIZE(CRenderMesh, 0x160);
RED4EXT_ASSERT_OFFSET(CRenderMesh, quantizationScale, 0x10);
RED4EXT_ASSERT_OFFSET(CRenderMesh, quantizationBias, 0x20);
RED4EXT_ASSERT_OFFSET(CRenderMesh, vertexBufferID, 0x30);
RED4EXT_ASSERT_OFFSET(CRenderMesh, indexBufferID, 0x34);
RED4EXT_ASSERT_OFFSET(CRenderMesh, chunks, 0xA0);

struct CRenderMorphTargetMesh : CRenderMesh
{
    uint8_t unk160[0x168 - 0x160]; // 160 - Ref-counted IRenderObject pointer
    uint32_t baseVertexBufferID;   // 168
    uint8_t unk16C[0x170 - 0x16c]; // 16C
};
RED4EXT_ASSERT_SIZE(CRenderMorphTargetMesh, 0x170);
RED4EXT_ASSERT_OFFSET(CRenderMorphTargetMesh, baseVertexBufferID, 0x168);
} // namespace RED4ext
