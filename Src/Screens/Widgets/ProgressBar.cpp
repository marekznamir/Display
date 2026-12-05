#include "Screens/Widgets/ProgressBar.hpp"

namespace Display {

extern u8g2_t u8g2;

SimpleProgressBar::SimpleProgressBar(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text, uint16_t& value_to_change)
 : Widget(x_offset, y_offset, text), progress_bar_val(&value_to_change)
{
}

void SimpleProgressBar::draw()
{
    u8g2_SetDrawColor(&u8g2, 1);
    u8g2_SetFont(&u8g2, u8g2_font_t0_12_tr);
    u8g2_DrawStr(&u8g2, 4 + _x_offset, 12 + _y_offset, _text);

    u8g2_DrawFrame(&u8g2, 5 + _x_offset, 15 + _y_offset, SIMPLE_PROGRESS_BAR_OUTER_WIDTH, SIMPLE_PROGRESS_BAR_OUTER_HEIGHT);

    if(*progress_bar_val > 0)
    {
        u8g2_DrawBox(&u8g2, 9 + _x_offset, 19 + _y_offset, *progress_bar_val, SIMPLE_PROGRESS_BAR_INNER_HEIGHT);

        if(_selected && *progress_bar_val > 7)
        {
            u8g2_SetDrawColor(&u8g2, 0);
            u8g2_DrawBox(&u8g2, 14 + _x_offset, 23 + _y_offset, *progress_bar_val - 10, SIMPLE_PROGRESS_BAR_INNER_HEIGHT - 8);
            u8g2_SetDrawColor(&u8g2, 1);
        }
    }
}

void SimpleProgressBar::inc_small()
{
    *progress_bar_val += SIMPLE_PROGRESS_BAR_INNER_SLAB_SMALL;
    if(*progress_bar_val > SIMPLE_PROGRESS_INNTER_MAX_WIDTH)
    {
        *progress_bar_val = 0;
    }
}

void SimpleProgressBar::inc_big()
{
    *progress_bar_val += SIMPLE_PROGRESS_BAR_INNER_SLAB_BIG;
    if(*progress_bar_val > SIMPLE_PROGRESS_INNTER_MAX_WIDTH)
    {
        *progress_bar_val = 0;
    }
}

}