#include "Screens/LearningScreen.hpp"
#include "DisplayContext.hpp"
#include "u8g2.h"

#include <algorithm>
#include <cstdint>
#include <utility>

namespace Display {

extern u8g2_t u8g2;

namespace {

constexpr int32_t VIEW_PADDING_PX = 8;
constexpr int64_t MIN_WORLD_SPAN = 20000;

struct ViewportTransform {
    int64_t two_center_x;
    int64_t two_center_y;
    int64_t scale_num;
    int64_t two_scale_den;
    int32_t screen_cx;
    int32_t screen_cy;

    int32_t scale_offset(int64_t two_delta) const
    {
        const int64_t num = two_delta * scale_num;
        const int64_t half_den = two_scale_den / 2;
        if (num >= 0)
        {
            return static_cast<int32_t>((num + half_den) / two_scale_den);
        }
        return -static_cast<int32_t>((-num + half_den) / two_scale_den);
    }

    int to_screen_x(int32_t x) const
    {
        const int64_t two_dx = 2LL * static_cast<int64_t>(x) - two_center_x;
        const int sx = static_cast<int>(screen_cx + scale_offset(two_dx));
        return std::clamp(sx, 0, static_cast<int>(SCREEN_W) - 1);
    }

    int to_screen_y(int32_t y) const
    {
        const int64_t two_dy = 2LL * static_cast<int64_t>(y) - two_center_y;
        const int sy = static_cast<int>(screen_cy - scale_offset(two_dy));
        return std::clamp(sy, 0, static_cast<int>(SCREEN_H) - 1);
    }
};

ViewportTransform make_fit_transform(int32_t min_x, int32_t max_x, int32_t min_y, int32_t max_y)
{
    constexpr int64_t avail_w = static_cast<int64_t>(SCREEN_W) - 2 * VIEW_PADDING_PX;
    constexpr int64_t avail_h = static_cast<int64_t>(SCREEN_H) - 2 * VIEW_PADDING_PX;
    constexpr int32_t screen_cx = static_cast<int32_t>(SCREEN_W) / 2;
    constexpr int32_t screen_cy = static_cast<int32_t>(SCREEN_H) / 2;

    const int64_t world_w = std::max(static_cast<int64_t>(max_x) - static_cast<int64_t>(min_x), MIN_WORLD_SPAN);
    const int64_t world_h = std::max(static_cast<int64_t>(max_y) - static_cast<int64_t>(min_y), MIN_WORLD_SPAN);

    const bool fit_width = (avail_w * world_h) <= (avail_h * world_w);
    const int64_t scale_num = fit_width ? avail_w : avail_h;
    const int64_t scale_den = fit_width ? world_w : world_h;

    return ViewportTransform{
        static_cast<int64_t>(min_x) + static_cast<int64_t>(max_x),
        static_cast<int64_t>(min_y) + static_cast<int64_t>(max_y),
        scale_num,
        2 * scale_den,
        screen_cx,
        screen_cy,
    };
}

}

LearningScreen::LearningScreen(std::function<void(ScreenId)> request_screen_callback)
    : _request_screen_callback(std::move(request_screen_callback))
{
}

void LearningScreen::update_bounds()
{
    if (display_cords.get_size == nullptr || display_cords.get_point == nullptr)
    {
        _cached_size = 0;
        return;
    }

    const std::size_t size = display_cords.get_size();
    if (size == 0)
    {
        _cached_size = 0;
        return;
    }

    if (size < _cached_size || _cached_size == 0)
    {
        const DisplayPoint p0 = display_cords.get_point(0);
        _min_x = _max_x = p0.x;
        _min_y = _max_y = p0.y;
        _cached_size = 1;
    }

    for (std::size_t i = _cached_size; i < size; ++i)
    {
        const DisplayPoint p = display_cords.get_point(i);
        _min_x = std::min(_min_x, p.x);
        _max_x = std::max(_max_x, p.x);
        _min_y = std::min(_min_y, p.y);
        _max_y = std::max(_max_y, p.y);
    }

    _cached_size = size;
}

void LearningScreen::draw()
{
    u8g2_ClearBuffer(&u8g2);
    u8g2_SetBitmapMode(&u8g2, 1);
    u8g2_SetFontMode(&u8g2, 1);
    u8g2_SetDrawColor(&u8g2, 1);

    update_bounds();

    const std::size_t size =
        (display_cords.get_size != nullptr && display_cords.get_point != nullptr)
            ? display_cords.get_size()
            : 0;

    if (size == 0)
    {
        u8g2_SetFont(&u8g2, u8g2_font_6x12_tr);
        u8g2_DrawStr(&u8g2, 57, 84, "Waiting for points...");
        u8g2_SendBuffer(&u8g2);
        return;
    }

    const ViewportTransform view = make_fit_transform(_min_x, _max_x, _min_y, _max_y);

    const DisplayPoint first = display_cords.get_point(0);
    int prev_sx = view.to_screen_x(first.x);
    int prev_sy = view.to_screen_y(first.y);
    const int start_sx = prev_sx;
    const int start_sy = prev_sy;

    u8g2_DrawPixel(&u8g2, static_cast<u8g2_uint_t>(prev_sx), static_cast<u8g2_uint_t>(prev_sy));

    for (std::size_t i = 1; i < size; i += 10)
    {
        const DisplayPoint pt = display_cords.get_point(i);
        const int sx = view.to_screen_x(pt.x);
        const int sy = view.to_screen_y(pt.y);
        if (sx != prev_sx || sy != prev_sy)
        {
            u8g2_DrawLine(
                &u8g2,
                static_cast<u8g2_uint_t>(prev_sx),
                static_cast<u8g2_uint_t>(prev_sy),
                static_cast<u8g2_uint_t>(sx),
                static_cast<u8g2_uint_t>(sy));
            prev_sx = sx;
            prev_sy = sy;
        }
    }

    u8g2_DrawCircle(&u8g2, static_cast<u8g2_uint_t>(start_sx), static_cast<u8g2_uint_t>(start_sy), 2, U8G2_DRAW_ALL);
    u8g2_DrawDisc(&u8g2, static_cast<u8g2_uint_t>(prev_sx), static_cast<u8g2_uint_t>(prev_sy), 2, U8G2_DRAW_ALL);

    u8g2_SendBuffer(&u8g2);
}

void LearningScreen::phy_btn_up()
{
}

void LearningScreen::phy_btn_down()
{
}

void LearningScreen::phy_btn_ok()
{
}

void LearningScreen::phy_btn_back()
{
    if (_request_screen_callback)
    {
        _request_screen_callback(ScreenId::MAIN_SCREEN);
    }
}

void LearningScreen::phy_btn_view()
{
}

void LearningScreen::phy_btn_fn()
{
}

}
