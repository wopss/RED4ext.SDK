#pragma once

// clang-format off

// This file is generated from the Game's Reflection data

#include <cstdint>
#include <RED4ext/Common.hpp>
#include <RED4ext/Scripting/Natives/Generated/game/ui/LoadUISendModInfoToUpdateCallback.hpp>
#include <RED4ext/Scripting/Natives/Generated/game/ui/MenuGameController.hpp>
#include <RED4ext/Scripting/Natives/Generated/ink/EmptyCallback.hpp>

namespace RED4ext
{
namespace game::ui
{
struct SaveHandlingController : game::ui::MenuGameController
{
    static constexpr const char* NAME = "gameuiSaveHandlingController";
    static constexpr const char* ALIAS = NAME;

    uint8_t unk100[0x108 - 0x100]; // 100
    game::ui::LoadUISendModInfoToUpdateCallback NeedToDisplayLoadMenuUpdateModsPopup; // 108
    ink::EmptyCallback ModVerifLoadingPopupBegin; // 140
    ink::EmptyCallback ModVerifPopupEnd; // 178
    uint8_t unk1B0[0x278 - 0x1B0]; // 1B0
};
RED4EXT_ASSERT_SIZE(SaveHandlingController, 0x278);
} // namespace game::ui
using gameuiSaveHandlingController = game::ui::SaveHandlingController;
} // namespace RED4ext

// clang-format on
