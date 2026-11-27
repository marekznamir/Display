#include "u8g2.h"

constexpr u8g2_uint_t SIMPLE_BUTTON_WIDTH = 230;
constexpr u8g2_uint_t SIMPLE_BUTTON_HEIGHT = 30;

class SimpleButton {
private:
    u8g2_uint_t _x_offset;
    u8g2_uint_t _y_offset;
    char _text[32];
    bool _selected = false;
public:
    SimpleButton() = default;
    SimpleButton(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text);
    void draw();
    void select();
    void unselect();
};