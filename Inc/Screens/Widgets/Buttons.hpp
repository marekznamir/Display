#pragma once

#include "Screens/Widgets/Widget.hpp"
#include "u8g2.h"

namespace Display {

constexpr u8g2_uint_t SIMPLE_BUTTON_WIDTH = 230;
constexpr u8g2_uint_t SIMPLE_BUTTON_HEIGHT = 30;

class SimpleButton : public Widget<SimpleButton> {
public:
    SimpleButton() = default;
    SimpleButton(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text);
    void draw();
};

}