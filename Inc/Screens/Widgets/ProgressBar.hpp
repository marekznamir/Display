#include "u8g2.h"

constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_OUTER_WIDTH = 232;
constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_OUTER_HEIGHT = 29;

constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_INNER_SLAB_SMALL = SIMPLE_PROGRESS_BAR_OUTER_WIDTH / 29;
constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_INNER_SLAB_BIG = SIMPLE_PROGRESS_BAR_INNER_SLAB_SMALL * 2;
constexpr u8g2_uint_t SIMPLE_PROGRESS_INNTER_MAX_WIDTH = SIMPLE_PROGRESS_BAR_OUTER_WIDTH - 8;
constexpr u8g2_uint_t SIMPLE_PROGRESS_BAR_INNER_HEIGHT = SIMPLE_PROGRESS_BAR_OUTER_HEIGHT - 8;

class SimpleProgressBar {
private:
    u8g2_uint_t _x_offset;
    u8g2_uint_t _y_offset;
    char _text[32];
    bool _selected = false;

    u8g2_uint_t progress_bar_val{};
public:
    SimpleProgressBar() = default;
    SimpleProgressBar(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text);
    void draw();
    void select();
    void unselect();

    void inc_small();
    void inc_big();
};