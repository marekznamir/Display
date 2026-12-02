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