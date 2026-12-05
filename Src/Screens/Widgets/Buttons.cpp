#include "Screens/Widgets/Buttons.hpp"

namespace Display {

extern u8g2_t u8g2;

SimpleButton::SimpleButton(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text)
 : Widget(x_offset, y_offset, text)
{
}

void SimpleButton::draw()
{
    u8g2_SetDrawColor(&u8g2, 1);
    u8g2_DrawBox(&u8g2, 5 + _x_offset, 5 + _y_offset, SIMPLE_BUTTON_WIDTH, SIMPLE_BUTTON_HEIGHT);
    if(_selected)
    {
        u8g2_SetDrawColor(&u8g2, 2);
        u8g2_DrawBox(&u8g2, 7 + _x_offset, 7 + _y_offset, SIMPLE_BUTTON_WIDTH - 4, SIMPLE_BUTTON_HEIGHT - 4);
    }

    u8g2_SetDrawColor(&u8g2, 2);
    u8g2_SetFont(&u8g2, u8g2_font_t0_16_tr);

    u8g2_DrawStr(&u8g2, 14 + _x_offset, 24 + _y_offset, _text);
    u8g2_SetDrawColor(&u8g2, 1);
}

}