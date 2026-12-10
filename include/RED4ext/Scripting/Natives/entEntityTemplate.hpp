#pragma once

#include <RED4ext/CName.hpp>
#include <RED4ext/Common.hpp>
#include <RED4ext/Containers/DynArray.hpp>
#include <RED4ext/Handle.hpp>
#include <RED4ext/NativeTypes.hpp>
#include <RED4ext/Package.hpp>
#include <RED4ext/Scripting/Natives/Generated/ent/TemplateAppearance.hpp>
#include <RED4ext/Scripting/Natives/Generated/ent/TemplateBindingOverride.hpp>
#include <RED4ext/Scripting/Natives/Generated/ent/TemplateComponentBackendDataOverrideInfo.hpp>
#include <RED4ext/Scripting/Natives/Generated/ent/TemplateComponentResolveSettings.hpp>
#include <RED4ext/Scripting/Natives/Generated/ent/TemplateInclude.hpp>
#include <RED4ext/Scripting/Natives/Generated/res/StreamedResource.hpp>

namespace RED4ext
{
struct CResource;

namespace ent
{
struct VisualTagsSchema;

struct EntityTemplate : res::StreamedResource
{
    static constexpr const char* NAME = "entEntityTemplate";
    static constexpr const char* ALIAS = NAME;

    DynArray<TemplateInclude> includes;                                      // 40
    DynArray<TemplateAppearance> appearances;                                // 50
    CName defaultAppearance;                                                 // 60
    DynArray<TemplateComponentResolveSettings> componentResolveSettings;     // 68
    DynArray<TemplateBindingOverride> bindingOverrides;                      // 78
    DynArray<TemplateComponentBackendDataOverrideInfo> backendDataOverrides; // 88
    Handle<VisualTagsSchema> visualTagsSchema;                               // 98
    EntityLayout localDataHeader;                                            // A8
    DataBuffer localData;                                                    // 118
    EntityLayout includeInstanceBufferHeader;                                // 140
    DataBuffer includeInstanceBuffer;                                        // 1B0
    EntityLayout compiledDataHeader;                                         // 1D8
    DataBuffer compiledData;                                                 // 248
    DynArray<RaRef<CResource>> resolvedDependencies;                         // 270
    DynArray<Ref<CResource>> inplaceResources;                               // 280
    uint8_t unk290[0x2A0 - 0x290];                                           // 290
    uint16_t compiledEntityLODFlags;                                         // 2A0
    uint8_t unk2A2[0x2B0 - 0x2A2];                                           // 2A2
};
RED4EXT_ASSERT_SIZE(EntityTemplate, 0x2B0);
} // namespace ent
} // namespace RED4ext
