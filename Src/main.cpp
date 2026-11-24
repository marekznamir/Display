#ifdef _WIN32

#include "DisplayController.hpp"
#include "u8g2.h"
#include <pybind11/pybind11.h>

namespace py = pybind11;

extern u8g2_t u8g2;

py::bytes getBuffer()
{
    const uint8_t* buf = u8g2_GetBufferPtr(&u8g2);
    const size_t size = 8u * u8g2_GetBufferTileWidth(&u8g2) * u8g2_GetBufferTileHeight(&u8g2);
    return py::bytes(reinterpret_cast<const char*>(buf), size);
}

void onButtonPressed(PhyButton button, DisplayController& display_controller_instance) {
    display_controller_instance.phy_button_pressed(button);
}

PYBIND11_MODULE(Display, m, py::mod_gil_not_used()) {
    m.doc() = "Display module"; 

    m.def("getBuffer", &getBuffer, py::return_value_policy::reference, "A function that returns the buffer pointer");

    py::enum_<PhyButton>(m, "PhyButton")
        .value("UP", PhyButton::UP)
        .value("DOWN", PhyButton::DOWN)
        .value("OK", PhyButton::OK)
        .value("BACK", PhyButton::BACK)
        .value("VIEW", PhyButton::VIEW)
        .value("FN", PhyButton::FN);

    m.def("onButtonPressed", &onButtonPressed, py::arg("button"), py::arg("display_controller_instance"), "A function that handles button presses");

    py::class_<DisplayController>(m, "DisplayController")
        .def(py::init<>())
        .def("init", &DisplayController::init)
        .def("draw", &DisplayController::draw);
}

#endif
