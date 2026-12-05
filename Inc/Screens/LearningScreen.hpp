#pragma once

#include "Screens/IScreen.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>

namespace Display {

class LearningScreen : public IScreen<LearningScreen> {
private:
    std::function<void(ScreenId)> _request_screen_callback;
    std::size_t _cached_size = 0;
    int32_t _min_x = 0;
    int32_t _max_x = 0;
    int32_t _min_y = 0;
    int32_t _max_y = 0;

    void update_bounds();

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

}
