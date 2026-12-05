#pragma once

#include <variant>

#include "Screens/IScreen.hpp"
#include "Terminal/Terminal.hpp"
#include "Screens/TerminalScreen.hpp"
#include "Screens/MainScreen.hpp"
#include "Screens/SettingsScreen.hpp"
#include "Screens/LearningScreen.hpp"

namespace Display {

namespace cmd = Command;

extern cmd::Terminal terminal0;

class DisplayController {
private:
    std::variant<MainScreen, TerminalScreen, SettingsScreen, LearningScreen> currentScreen;

    template<typename screen, typename... Args>
    void set_screen(Args&&... args);
public:
    DisplayController();
    ~DisplayController();

    void init();

    void draw();

    void request_screen(ScreenId screen_id);

    void phy_button_pressed(uint8_t phy_button_id);

    void process_data();
};

}
