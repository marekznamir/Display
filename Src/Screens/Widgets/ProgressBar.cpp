#include "Screens/Widgets/ProgressBar.hpp"

#include <cstring>

extern u8g2_t u8g2;

SimpleProgressBar::SimpleProgressBar(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text)
 : _x_offset(x_offset), _y_offset(y_offset) 
{
    strcpy(_text, text);
}

void SimpleProgressBar::draw()
{
    u8g2_ClearBuffer(&u8g2);
    u8g2_SetBitmapMode(&u8g2, 1);
    u8g2_SetFontMode(&u8g2, 1);

    u8g2_SetFont(&u8g2, u8g2_font_t0_12_tr);
    u8g2_DrawStr(&u8g2, 3 + _x_offset, 12 + _y_offset, _text);

    u8g2_DrawFrame(&u8g2, 4 + _x_offset, 15 + _y_offset, SIMPLE_PROGRESS_BAR_OUTER_WIDTH, SIMPLE_PROGRESS_BAR_OUTER_HEIGHT);

    u8g2_DrawBox(&u8g2, 8 + _x_offset, 19 + _y_offset, progress_bar_val, SIMPLE_PROGRESS_BAR_INNER_HEIGHT);
    u8g2_SendBuffer(&u8g2);
}

void SimpleProgressBar::select()
{
    _selected = true;
}

void SimpleProgressBar::unselect()
{
    _selected = false;
}

void SimpleProgressBar::inc_small()
{
    progress_bar_val += SIMPLE_PROGRESS_BAR_INNER_SLAB_SMALL;
    if(progress_bar_val > SIMPLE_PROGRESS_INNTER_MAX_WIDTH)
    {
        progress_bar_val = 0;
    }
}

void SimpleProgressBar::inc_big()
{
    progress_bar_val += SIMPLE_PROGRESS_BAR_INNER_SLAB_BIG;
    if(progress_bar_val > SIMPLE_PROGRESS_INNTER_MAX_WIDTH)
    {
        progress_bar_val = 0;
    }
}