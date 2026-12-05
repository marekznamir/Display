#pragma once

#include <cstddef>
#include <cstdint>

namespace Display {

constexpr uint8_t BTN_UP = 0;
constexpr uint8_t BTN_DOWN = 1;
constexpr uint8_t BTN_OK = 2;
constexpr uint8_t BTN_BACK = 3;
constexpr uint8_t BTN_VIEW = 4;
constexpr uint8_t BTN_FN = 5;

constexpr std::size_t SCREEN_W = 240;
constexpr std::size_t SCREEN_H = 160;

using ScreenId = uint8_t;

constexpr uint8_t MAIN_SCREEN = 0x00;
constexpr uint8_t TERMINAL_SCREEN = 0x01;
constexpr uint8_t SETTINGS_SCREEN = 0x02;
constexpr uint8_t LEARNING_SCREEN = 0x03;

template <typename T>
class IScreen {
public:
    IScreen() = default;
    void draw();
    void phy_button_pressed(uint8_t phy_button_id);
};

}

