#include "Screens/IScreen.hpp"
#include "Screens/Widgets/ProgressBar.hpp"
#include "u8g2.h"

#include <cstring>

#include <functional>

class SettingsScreen : public IScreen<SettingsScreen> {
private:
    SimpleProgressBar brightness;

    std::function<void(ScreenId)> _request_screen_callback;
public:
    SettingsScreen() = default;
    SettingsScreen(std::function<void(ScreenId)> request_screen_callback);

    void draw();

    void phy_btn_up();
    void phy_btn_down();
    void phy_btn_ok();
    void phy_btn_back();
    void phy_btn_view();
    void phy_btn_fn();
};