#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>

namespace Display {

typedef struct {
    uint16_t* brightness_level = nullptr;
    std::function<void()> _request_save_settings_callback = [](){}; // empty fun for _WIN32
    std::function<void()> _request_track_session_start_callback = [](){}; // empty fun for _WIN32
} DisplayCfg_t;

extern DisplayCfg_t DisplayCfg;

struct DisplayPoint {
    int32_t x;
    int32_t y;
    uint32_t t;
    int32_t headMot;
};

struct DisplayCords {
    std::size_t (*get_size)() = nullptr;
    DisplayPoint (*get_point)(std::size_t idx) = nullptr;
};

extern DisplayCords display_cords;

inline void set_brightness_level(uint16_t* device_brightness_level)
{
    DisplayCfg.brightness_level = device_brightness_level;
}

inline void set_save_settings_callback(std::function<void()> request_save_settings_callback)
{
    DisplayCfg._request_save_settings_callback = request_save_settings_callback;
}

inline void set_track_session_start_callback(std::function<void()> request_track_session_start_callback)
{
    DisplayCfg._request_track_session_start_callback = request_track_session_start_callback;
}

inline void display_cfg_init()
{

}

inline void request_settings_save()
{
    DisplayCfg._request_save_settings_callback();
}

inline void request_track_session_start()
{
    DisplayCfg._request_track_session_start_callback();
}

inline void set_display_cords(
    std::size_t (*get_size)(),
    DisplayPoint (*get_point)(std::size_t idx))
{
    display_cords.get_size = get_size;
    display_cords.get_point = get_point;
}

}
