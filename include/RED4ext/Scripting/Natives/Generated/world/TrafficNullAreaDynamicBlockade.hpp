#pragma once

// clang-format off

// This file is generated from the Game's Reflection data

#include <cstdint>
#include <RED4ext/Common.hpp>
#include <RED4ext/Containers/DynArray.hpp>
#include <RED4ext/Scripting/Natives/Generated/world/TrafficLaneUID.hpp>

namespace RED4ext
{
namespace world
{
struct TrafficNullAreaDynamicBlockade
{
    static constexpr const char* NAME = "worldTrafficNullAreaDynamicBlockade";
    static constexpr const char* ALIAS = NAME;

    uint64_t areaID; // 00
    DynArray<uint64_t> offmeshLinks; // 08
    DynArray<world::TrafficLaneUID> affectedTrafficLanes; // 18
    bool permanentlyEnabledByDefault; // 28
    bool disableAutodrive; // 29
    bool disableGPS; // 2A
    uint8_t unk2B[0x30 - 0x2B]; // 2B
};
RED4EXT_ASSERT_SIZE(TrafficNullAreaDynamicBlockade, 0x30);
} // namespace world
using worldTrafficNullAreaDynamicBlockade = world::TrafficNullAreaDynamicBlockade;
} // namespace RED4ext

// clang-format on
