#include "u8g2.h"

#include <functional>

constexpr u8g2_uint_t SIMPLE_BUTTON_WIDTH = 230;
constexpr u8g2_uint_t SIMPLE_BUTTON_HEIGHT = 30;

class SimpleButton {
private:
    u8g2_uint_t _x_offset;
    u8g2_uint_t _y_offset;
    char _text[32];
    bool _selected = false;
    std::function<void()> _ok_btn_callback;
public:
    SimpleButton() = default;
    SimpleButton(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text, std::function<void()> ok_btn_callback);
    void draw();
    void select();
    void unselect();
    void ok_btn();
};