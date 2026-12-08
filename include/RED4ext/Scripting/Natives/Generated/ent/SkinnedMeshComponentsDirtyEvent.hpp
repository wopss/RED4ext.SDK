#pragma once

// clang-format off

// This file is generated from the Game's Reflection data

#include <cstdint>
#include <RED4ext/Common.hpp>
#include <RED4ext/Scripting/Natives/Generated/red/Event.hpp>

namespace RED4ext
{
namespace ent
{
struct SkinnedMeshComponentsDirtyEvent : red::Event
{
    static constexpr const char* NAME = "entSkinnedMeshComponentsDirtyEvent";
    static constexpr const char* ALIAS = NAME;

};
RED4EXT_ASSERT_SIZE(SkinnedMeshComponentsDirtyEvent, 0x40);
} // namespace ent
using entSkinnedMeshComponentsDirtyEvent = ent::SkinnedMeshComponentsDirtyEvent;
} // namespace RED4ext

// clang-format on
