#include "DisplayController.hpp"
#include "Callbacks.hpp"
#include "DisplayContext.hpp"
#include <functional>

#include <u8g2.h>

#ifdef _WIN32
#include "Terminal/Terminal.hpp"
#endif

namespace Display {

u8g2_t u8g2;

#ifdef _WIN32

namespace cmd = Command;
cmd::Terminal terminal0;

#endif

DisplayCfg_t DisplayCfg;
DisplayCords display_cords;

template<typename Screen, typename... Args>
void DisplayController::set_screen(Args&&... args)
{
    currentScreen.emplace<Screen>(std::forward<Args>(args)...);
}


DisplayController::DisplayController() 
{

}

DisplayController::~DisplayController()
{
    
}

void DisplayController::init() 
{
    currentScreen = MainScreen([this](ScreenId screen_id)
    {
        this->request_screen(screen_id);
    });

    display_cfg_init();

    #ifdef _WIN32
        u8g2_Setup_uc1698_240x160_f(
            &u8g2,
            U8G2_R0,
            [](u8x8_t* u8x8, uint8_t msg, uint8_t arg_int, void* arg_ptr) -> uint8_t {
                return 1; // Dummy implementation for Windows for byte sending
            },
            [](u8x8_t* u8x8, uint8_t msg, uint8_t arg_int, void* arg_ptr) -> uint8_t {
                return 1; // Dummy implementation for Windows for GPIO and delay
            }
        );
    #endif

    #ifdef STM32H7A3xx
        u8g2_Setup_uc1698_240x160_f(
            &u8g2,
            U8G2_R0,
            u8x8_byte_4wire_hw_spi,
            u8x8_gpio_and_delay_stm32
        );

    #endif

    u8g2_InitDisplay(&u8g2);
    u8g2_SetPowerSave(&u8g2, 0);
    u8g2_SetContrast(&u8g2, 50);
    u8g2_ClearBuffer(&u8g2);
}

void DisplayController::draw() 
{
    std::visit([](auto&& screen){
        screen.draw();
    }, currentScreen);
}

void DisplayController::request_screen(ScreenId screen_id)
{
    switch(screen_id)
    {
        case MAIN_SCREEN:
            set_screen<MainScreen>([this](ScreenId screen_id)
            {
                this->request_screen(screen_id);
            });
            break;
        case TERMINAL_SCREEN:
            set_screen<TerminalScreen>(terminal0);
            break;
        case SETTINGS_SCREEN:
            set_screen<SettingsScreen>([this](ScreenId screen_id)
            {
                this->request_screen(screen_id);
            });
            break;
        case LEARNING_SCREEN:
        set_screen<LearningScreen>([this](ScreenId screen_id)
        {
            this->request_screen(screen_id);
        });
        break;
    }
}

void DisplayController::phy_button_pressed(uint8_t phy_btn)
{
    std::visit([phy_btn](auto&& screen){
        screen.phy_button_pressed(phy_btn);
    }, currentScreen);
}

void DisplayController::process_data()
{

}

}