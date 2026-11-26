#pragma once

#include <variant>

#include "Screens/IScreen.hpp"
#include "Terminal/Terminal.hpp"
#include "Screens/TerminalScreen.hpp"
#include "Screens/MainScreen.hpp"


namespace cmd = Command;

extern cmd::Terminal terminal0;

class DisplayController {
private:
    std::variant<MainScreen, TerminalScreen> currentScreen;
public:
    DisplayController();
    ~DisplayController();

    void init();

    void draw();

    template<typename screen, typename... Args>
    void set_screen(Args&&... args);

    void phy_button_pressed(PhyButton phy_button);
};
