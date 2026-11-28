#include "Screens/SettingsScreen.hpp"

extern u8g2_t u8g2;

SettingsScreen::SettingsScreen(std::function<void(ScreenId)> request_screen_callback) : _request_screen_callback(request_screen_callback)
{
    widgets[0] = SimpleProgressBar(0, 0, "Brightness");
    std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[0]);

    widgets[1] = SimpleButton(0, 45, "test");
}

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

        std::visit([](auto&& _widget){
            _widget.select();
        }, widgets[currently_selected]);

        currently_selected = 0;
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

}

void SettingsScreen::phy_btn_view()
{
    
}

void SettingsScreen::phy_btn_fn()
{
    switch(currently_selected)
    {
        case 0: // brightness
            std::get<SimpleProgressBar>(widgets[0]).inc_big();
            break;
    }
}