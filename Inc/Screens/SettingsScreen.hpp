#pragma once

#include "Screens/IScreen.hpp"
#include "Screens/Widgets/ProgressBar.hpp"
#include "Screens/Widgets/Buttons.hpp"

#include "u8g2.h"

#include <cstring>
#include <functional>
#include <variant>

namespace Display {

using WidgetVariant = std::variant<SimpleButton, SimpleProgressBar>;

constexpr std::size_t SETTINGS_WIDGETS_SIZE = 1;

class SettingsScreen : public IScreen<SettingsScreen> {
private:
    WidgetVariant widgets[SETTINGS_WIDGETS_SIZE];
    std::size_t currently_selected = 0;

    std::function<void(ScreenId)> _request_screen_callback;
public:
    SettingsScreen() = default;
    SettingsScreen(std::function<void(ScreenId)> request_screen_callback);
    ~SettingsScreen();

    void draw();

    void phy_btn_up();
    void phy_btn_down();
    void phy_btn_ok();
    void phy_btn_back();
    void phy_btn_view();
    void phy_btn_fn();
};

}