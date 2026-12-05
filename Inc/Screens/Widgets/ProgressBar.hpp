#pragma once

#include "Screens/Widgets/Widget.hpp"
#include "u8g2.h"

namespace Display {

constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_OUTER_WIDTH = 230;
constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_OUTER_HEIGHT = 30;

constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_INNER_SLAB_SMALL = SIMPLE_PROGRESS_BAR_OUTER_WIDTH / 23;
constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_INNER_SLAB_BIG = SIMPLE_PROGRESS_BAR_INNER_SLAB_SMALL * 2;
constexpr u8g2_uint_t SIMPLE_PROGRESS_INNTER_MAX_WIDTH = SIMPLE_PROGRESS_BAR_OUTER_WIDTH - 8;
constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_INNER_HEIGHT = SIMPLE_PROGRESS_BAR_OUTER_HEIGHT - 8;

class SimpleProgressBar : public Widget<SimpleProgressBar> {
private:
    u8g2_uint_t* progress_bar_val = nullptr;
public:
    SimpleProgressBar() = default;
    SimpleProgressBar(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text, uint16_t &value_to_change);
    void draw();

    void inc_small();
    void inc_big();
};

}