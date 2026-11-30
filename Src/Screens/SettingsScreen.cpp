#include "Screens/SettingsScreen.hpp"
#include "DisplayController.hpp"

#ifdef STM32H7A3xx

#include "../../../AppContext.hpp"
#include "../../../SD_CARD/SD_CARD.h"

#endif

extern u8g2_t u8g2;

SettingsScreen::SettingsScreen(std::function<void(ScreenId)> request_screen_callback) : _request_screen_callback(request_screen_callback)
{
    widgets[0] = SimpleProgressBar(0, 0, "Brightness", DeviceCfg.brightness_level);

    std::visit([](auto&& _widget){ // progress bar selected from the get go
            _widget.select();
        }, widgets[0]);

    widgets[1] = SimpleButton(0, 45, "test");
}

SettingsScreen::~SettingsScreen()
{
    #ifdef STM32H7A3xx

    save_settings();

    #endif
}

bool pressed_fn = false;

constexpr uint8_t FRAMES_TO_DISPLAY_INIT = 10;
uint8_t frames_to_display_saved = FRAMES_TO_DISPLAY_INIT;

void SettingsScreen::draw()
{
    u8g2_ClearBuffer(&u8g2);
    u8g2_SetBitmapMode(&u8g2, 1);
    u8g2_SetFontMode(&u8g2, 1);

    for(auto& widget : widgets)
    {
        std::visit([](auto&& w){
            w.draw();
        }, widget);
    }

    if(pressed_fn)
    {
        u8g2_DrawBox(&u8g2, 90, 59, 62, 21);
        u8g2_SetDrawColor(&u8g2, 2);
        u8g2_SetFont(&u8g2, u8g2_font_t0_22_tr);
        u8g2_DrawStr(&u8g2, 93, 76, "Saved");

        if(frames_to_display_saved > 0)
        {
            frames_to_display_saved--;
        }
        else 
        {
            pressed_fn = false;
            frames_to_display_saved = FRAMES_TO_DISPLAY_INIT;
        }
    }

    u8g2_SendBuffer(&u8g2);
}

void SettingsScreen::phy_btn_up()
{
    if(currently_selected == SIZE_MAX)
    {
        std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[0]);

        currently_selected = 0;
    }
    else if(currently_selected > 0 && currently_selected < SETTINGS_WIDGETS_SIZE)
    {
        std::visit([](auto&& _widget){
            _widget.unselect();
        }, widgets[currently_selected]);

        currently_selected--;

        std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[currently_selected]);
    }
    else
    {
        std::visit([](auto&& _widget){
            _widget.unselect();
        }, widgets[currently_selected]);

        std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[SETTINGS_WIDGETS_SIZE - 1]);

        currently_selected = SETTINGS_WIDGETS_SIZE - 1;
    }
}

void SettingsScreen::phy_btn_down()
{
    if(currently_selected == SIZE_MAX)
    {
        std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[0]);

        currently_selected = 0;
    }
    else if(currently_selected < SETTINGS_WIDGETS_SIZE - 1)
    {
        std::visit([](auto&& _widget){
            _widget.unselect();
        }, widgets[currently_selected]);

        currently_selected++;

        std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[currently_selected]);
    }
    else
    {
        std::visit([](auto&& _widget){
            _widget.unselect();
        }, widgets[currently_selected]);

        currently_selected = 0;

        std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[currently_selected]);
    }
}

void SettingsScreen::phy_btn_ok()
{
    switch(currently_selected)
    {
        case 0: // brightness
            std::get<SimpleProgressBar>(widgets[0]).inc_small();
            break;
    }
}

void SettingsScreen::phy_btn_back()
{
    _request_screen_callback(ScreenId::MAIN_SCREEN);
}

void SettingsScreen::phy_btn_view()
{
    
}

void SettingsScreen::phy_btn_fn()
{
    #ifdef STM32H7A3xx

    pressed_fn = true;

    save_settings();

    #endif
}