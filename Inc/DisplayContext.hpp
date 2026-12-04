#pragma once

#include <stdint.h>
#include <functional>

typedef struct {
    uint16_t* brightness_level = nullptr;
    std::function<void()> _request_save_settings_callback = [](){}; // empty fun for _WIN32
} DisplayCfg_t;

extern DisplayCfg_t DisplayCfg;

static void set_brightness_level(uint16_t* device_brightness_level)
{
    DisplayCfg.brightness_level = device_brightness_level;
}

static void set_save_settings_callback(std::function<void()> request_save_settings_callback)
{
    DisplayCfg._request_save_settings_callback = request_save_settings_callback;
}

static void display_cfg_init()
{

}

static void request_settings_save()
{
    DisplayCfg._request_save_settings_callback();
}

// temp solution

struct Point {
    int32_t x;
    int32_t y;
    uint32_t t;
    int32_t headMot;

    Point() = default;
    Point(int32_t _x, int32_t _y, uint32_t _t, int32_t _headMot = 0)
        : x(_x), y(_y), t(_t), headMot(_headMot) {}
};

constexpr std::size_t MAX_CORDS_SIZE = 43200;

struct Cords {
    std::size_t size{};
    Point* data = nullptr;

    void push_back(const Point& point)
    {
        if (data != nullptr && size < MAX_CORDS_SIZE)
        {
            data[size] = point;
            size++;
        }
    }
};

extern Point ref_cords_buf[MAX_CORDS_SIZE];
extern Cords ref_cords;
