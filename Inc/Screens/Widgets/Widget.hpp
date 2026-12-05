#pragma once

#include "u8g2.h"

#include <variant>

namespace Display {

template <typename T>
class Widget {
protected:
    u8g2_uint_t _x_offset;
    u8g2_uint_t _y_offset;
    char _text[32];
    bool _selected = false;
public:
    Widget() = default;
    Widget(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text);
    void draw();
    void select();
    void unselect();
};

}
