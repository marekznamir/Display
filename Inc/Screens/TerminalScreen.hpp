#pragma once

#include "Screens/IScreen.hpp"
#include "Terminal/Terminal.hpp"

namespace Display {

namespace cmd = Command;

class TerminalScreen : public IScreen<TerminalScreen> {
private:
    cmd::Terminal& terminalInstance;
public:
    TerminalScreen(cmd::Terminal &terminal);
    void draw();

    void phy_btn_up();
    void phy_btn_down();
    void phy_btn_ok();
    void phy_btn_back();
    void phy_btn_view();
    void phy_btn_fn();
};

}