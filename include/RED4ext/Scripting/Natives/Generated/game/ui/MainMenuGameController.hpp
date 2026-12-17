#pragma once

// clang-format off

// This file is generated from the Game's Reflection data

#include <cstdint>
#include <RED4ext/Common.hpp>
#include <RED4ext/Scripting/Natives/Generated/game/ui/MenuItemListGameController.hpp>
#include <RED4ext/Scripting/Natives/Generated/game/ui/SendModInfoToUpdateCallback.hpp>
#include <RED4ext/Scripting/Natives/Generated/ink/CompoundWidgetReference.hpp>

namespace RED4ext
{
namespace game::ui
{
struct MainMenuGameController : game::ui::MenuItemListGameController
{
    static constexpr const char* NAME = "gameuiMainMenuGameController";
    static constexpr const char* ALIAS = "MainMenuGameController";

    game::ui::SendModInfoToUpdateCallback NeedToDisplayStartupUpdateModsPopup; // 298
    uint8_t unk2D0[0x2D8 - 0x2D0]; // 2D0
    ink::CompoundWidgetReference backgroundContainer; // 2D8
    uint8_t unk2F0[0x330 - 0x2F0]; // 2F0
};
RED4EXT_ASSERT_SIZE(MainMenuGameController, 0x330);
} // namespace game::ui
using gameuiMainMenuGameController = game::ui::MainMenuGameController;
using MainMenuGameController = game::ui::MainMenuGameController;
} // namespace RED4ext

// clang-format on
