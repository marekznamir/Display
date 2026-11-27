#include "Screens/SettingsScreen.hpp"

SettingsScreen::SettingsScreen(std::function<void(ScreenId)> request_screen_callback) : _request_screen_callback(request_screen_callback)
{
    brightness = SimpleProgressBar(0, 0, "Brightness");
}

void SettingsScreen::draw()
{
    brightness.draw();
}

void SettingsScreen::phy_btn_up()
{

}

void SettingsScreen::phy_btn_down()
{
    
}

void SettingsScreen::phy_btn_ok()
{
    
}

void SettingsScreen::phy_btn_back()
{

}

void SettingsScreen::phy_btn_view()
{
    
}

void SettingsScreen::phy_btn_fn()
{
    
}