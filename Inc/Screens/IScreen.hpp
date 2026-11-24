#pragma once

#include <cstddef>

constexpr std::size_t SCREEN_W = 240;
constexpr std::size_t SCREEN_H = 160;

enum class PhyButton {
    UP,
    DOWN,
    OK,
    BACK,
    VIEW,
    FN
};


template <typename T>
class IScreen {
public:
    IScreen() = default;
    void draw();
    void phy_button_pressed(PhyButton phy_button);
};

