#include "Screens/MainScreen.hpp"

extern u8g2_t u8g2;

MainScreen::MainScreen(std::function<void()> choose_track_callback,
     std::function<void()> learn_track_callback,
      std::function<void()> settings_callback)
{
    simple_buttons[0] = SimpleButton(0, 0, "Choose track", choose_track_callback);
    simple_buttons[1] = SimpleButton(0, 40, "Learn new track", learn_track_callback);
    simple_buttons[2] = SimpleButton(0, 80, "Settings", settings_callback);
}

void MainScreen::draw() 
{
    u8g2_ClearBuffer(&u8g2);
    u8g2_SetBitmapMode(&u8g2, 1);
    u8g2_SetFontMode(&u8g2, 1);

    for(std::size_t i{}; i < SIMPLE_BUTTONS_SIZE; i++)
    {
        simple_buttons[i].draw();
    }

    u8g2_SendBuffer(&u8g2);
}

void MainScreen::phy_btn_up()
{
    if(currently_selected == SIZE_MAX)
    {
        simple_buttons[0].select();
        currently_selected = 0;
    }
    else if(currently_selected > 0 && currently_selected < SIMPLE_BUTTONS_SIZE)
    {
        simple_buttons[currently_selected].unselect();
        currently_selected--;
        simple_buttons[currently_selected].select();
    }
    else
    {
        simple_buttons[currently_selected].unselect();
        simple_buttons[SIMPLE_BUTTONS_SIZE - 1].select();
        currently_selected = SIMPLE_BUTTONS_SIZE - 1;
    }
}

void MainScreen::phy_btn_down()
{
    if(currently_selected == SIZE_MAX)
    {
        simple_buttons[0].select();
        currently_selected = 0;
    }
    else if(currently_selected < SIMPLE_BUTTONS_SIZE - 1)
    {
        simple_buttons[currently_selected].unselect();
        currently_selected++;
        simple_buttons[currently_selected].select();
    }
    else
    {
        simple_buttons[currently_selected].unselect();
        simple_buttons[0].select();
        currently_selected = 0;
    }
}

void MainScreen::phy_btn_ok()
{
    simple_buttons[currently_selected].ok_btn();
}

void MainScreen::phy_btn_back()
{
    
}

void MainScreen::phy_btn_view()
{
    
}

void MainScreen::phy_btn_fn()
{
    
}