#pragma once

#include "Screens/IScreen.hpp"
#include "Screens/Widgets/Buttons.hpp"

#include <functional>

namespace Display {

constexpr std::size_t SIMPLE_BUTTONS_SIZE = 3;

class MainScreen : public IScreen<MainScreen> {
private:
    SimpleButton simple_buttons[SIMPLE_BUTTONS_SIZE];
    std::size_t currently_selected = SIZE_MAX;

    std::function<void(ScreenId)> _request_screen_callback;
public:
    MainScreen() = default;
    MainScreen(std::function<void(ScreenId)> request_screen_callback);

    void draw();

    void phy_btn_up();
    void phy_btn_down();
    void phy_btn_ok();
    void phy_btn_back();
    void phy_btn_view();
    void phy_btn_fn();
};

}