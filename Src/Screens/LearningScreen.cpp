#include "Screens\LearningScreen.hpp"
#include "DisplayContext.hpp"
#include "u8g2.h"

extern u8g2_t u8g2;

LearningScreen::LearningScreen(std::function<void(ScreenId)> request_screen_callback)
{

}

void LearningScreen::draw()
{
    u8g2_ClearBuffer(&u8g2);
    u8g2_SetBitmapMode(&u8g2, 1);
    u8g2_SetFontMode(&u8g2, 1);

    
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

}

void LearningScreen::phy_btn_view()
{

}

void LearningScreen::phy_btn_fn()
{

}