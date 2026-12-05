#include "Screens/Widgets/Widget.hpp"

#include "Screens/Widgets/Buttons.hpp"
#include "Screens/Widgets/ProgressBar.hpp"

#include <cstring>

namespace Display {

template <typename T>
Widget<T>::Widget(u8g2_uint_t x_offset, u8g2_uint_t y_offset, const char* text)
 : _x_offset(x_offset), _y_offset(y_offset)
{
    strcpy(_text, text);
}

template <typename T>
void Widget<T>::draw()
{
    static_cast<T*>(this)->draw();
}

template <typename T>
void Widget<T>::select()
{
    _selected = true;
}

template <typename T>
void Widget<T>::unselect()
{
    _selected = false;
}

template class Widget<SimpleButton>;
template class Widget<SimpleProgressBar>;

}
