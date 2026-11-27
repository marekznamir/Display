#include "Screens/IScreen.hpp"

#include "Screens/MainScreen.hpp"
#include "Screens/TerminalScreen.hpp"
#include "Screens/SettingsScreen.hpp"

template <typename T>
void IScreen<T>::draw()
{
    static_cast<T*>(this)->draw();
}

template <typename T>
void IScreen<T>::phy_button_pressed(PhyButton phy_btn)
{
    switch (phy_btn)
    {
        case PhyButton::UP:
        {
            static_cast<T*>(this)->phy_btn_up();
            break;
        }
        case PhyButton::DOWN:
        {
            static_cast<T*>(this)->phy_btn_down();
            break;
        }
        case PhyButton::OK:
        {
            static_cast<T*>(this)->phy_btn_ok();
            break;
        }
        case PhyButton::BACK:
        {
            static_cast<T*>(this)->phy_btn_back();
            break;
        }
        case PhyButton::VIEW:
        {
            static_cast<T*>(this)->phy_btn_view();
            break;
        }
        case PhyButton::FN:
        {
            static_cast<T*>(this)->phy_btn_fn();
            break;
        }

    }
}

template class IScreen<MainScreen>;
template class IScreen<TerminalScreen>;
template class IScreen<SettingsScreen>;