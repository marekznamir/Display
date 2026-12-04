#include "Screens\IScreen.hpp"

#include <functional>

class LearningScreen : public IScreen<LearningScreen> {
private:
    std::function<void(ScreenId)> _request_screen_callback;
public:
    LearningScreen() = default;
    LearningScreen(std::function<void(ScreenId)> request_screen_callback);

    void draw();

    void phy_btn_up();
    void phy_btn_down();
    void phy_btn_ok();
    void phy_btn_back();
    void phy_btn_view();
    void phy_btn_fn();
};