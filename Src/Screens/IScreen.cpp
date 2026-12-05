#include "Screens/IScreen.hpp"

#include "Screens/MainScreen.hpp"
#include "Screens/TerminalScreen.hpp"
#include "Screens/SettingsScreen.hpp"
#include "Screens/LearningScreen.hpp"

namespace Display {

template <typename T>
void IScreen<T>::draw()
{
    static_cast<T*>(this)->draw();
}

template <typename T>
void IScreen<T>::phy_button_pressed(uint8_t phy_btn)
{
    switch (phy_btn)
    {
        case BTN_UP:
        {
            static_cast<T*>(this)->phy_btn_up();
            break;
        }
        case BTN_DOWN:
        {
            static_cast<T*>(this)->phy_btn_down();
            break;
        }
        case BTN_OK:
        {
            static_cast<T*>(this)->phy_btn_ok();
            break;
        }
        case BTN_BACK:
        {
            static_cast<T*>(this)->phy_btn_back();
            break;
        }
        case BTN_VIEW:
        {
            static_cast<T*>(this)->phy_btn_view();
            break;
        }
        case BTN_FN:
        {
            static_cast<T*>(this)->phy_btn_fn();
            break;
        }

    }
}

template class IScreen<MainScreen>;
template class IScreen<TerminalScreen>;
template class IScreen<SettingsScreen>;
template class IScreen<LearningScreen>;

}