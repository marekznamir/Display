#ifdef _WIN32

#include "DisplayContext.hpp"
#include "DisplayController.hpp"
#include "u8g2.h"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <optional>
#include <vector>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace py = pybind11;
namespace fs = std::filesystem;

extern u8g2_t u8g2;

static uint16_t brightness_level = 50;

static_assert(sizeof(Point) == 16, "Point must be 16 bytes");

namespace {

constexpr const char* DEFAULT_POINTS_FILENAME =
    "2026-11-08_22-23-59_ks_red_bull_ring-ks_red_bull_ring_bmw_m3_e92_10hz.bin";

std::vector<Point> loaded_points;
std::size_t current_point_idx = 0;
bool load_attempted = false;
bool stream_exhausted = false;

fs::path findPointsDataPath()
{
    std::vector<fs::path> data_dirs;
    data_dirs.push_back(fs::current_path() / "data");
    data_dirs.push_back(fs::current_path().parent_path() / "data");

    HMODULE module_handle = nullptr;
    if (GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(&findPointsDataPath),
            &module_handle))
    {
        char module_path[MAX_PATH]{};
        const DWORD len = GetModuleFileNameA(module_handle, module_path, MAX_PATH);
        if (len > 0 && len < MAX_PATH)
        {
            const fs::path module_dir = fs::path(module_path).parent_path();
            data_dirs.push_back(module_dir / "data");
            data_dirs.push_back(module_dir.parent_path() / "data");
        }
    }

    for (const auto& dir : data_dirs)
    {
        std::error_code ec;
        if (!fs::exists(dir, ec) || !fs::is_directory(dir, ec))
        {
            continue;
        }

        const fs::path preferred = dir / DEFAULT_POINTS_FILENAME;
        if (fs::exists(preferred, ec) && fs::is_regular_file(preferred, ec))
        {
            return preferred;
        }

        for (const auto& entry : fs::directory_iterator(dir, ec))
        {
            if (entry.is_regular_file(ec) && entry.path().extension() == ".bin")
            {
                return entry.path();
            }
        }
    }

    return {};
}

bool ensurePointsLoaded()
{
    if (load_attempted)
    {
        return !loaded_points.empty();
    }
    load_attempted = true;

    const fs::path path = findPointsDataPath();
    if (path.empty())
    {
        return false;
    }

    std::error_code ec;
    const auto file_size = fs::file_size(path, ec);
    if (ec || file_size < sizeof(Point))
    {
        return false;
    }

    const std::size_t count = static_cast<std::size_t>(file_size / sizeof(Point));
    std::ifstream file(path, std::ifstream::binary);
    if (!file)
    {
        return false;
    }

    loaded_points.resize(count);
    file.read(reinterpret_cast<char*>(loaded_points.data()),
              static_cast<std::streamsize>(count * sizeof(Point)));
    if (!file)
    {
        loaded_points.clear();
        return false;
    }

    current_point_idx = 0;
    stream_exhausted = loaded_points.empty();
    return !loaded_points.empty();
}

void onPointFed(const Point& point, Cords& learning_cords, DisplayController& display_controller_instance)
{
    (void)point;
    (void)learning_cords;
    (void)display_controller_instance;
    // TODO: Forward point / ref_cords to Display / LearningScreen when drawing is implemented.
}

} // namespace

std::optional<Point> feedNextPoint(DisplayController& display_controller_instance, bool loop = true)
{
    if (!ensurePointsLoaded() || stream_exhausted)
    {
        return std::nullopt;
    }

    const Point pt = loaded_points[current_point_idx];
    ref_cords.push_back(pt);

    onPointFed(pt, ref_cords, display_controller_instance);

    current_point_idx++;
    if (current_point_idx >= loaded_points.size())
    {
        if (loop)
        {
            current_point_idx = 0;
            ref_cords.size = 0;
        }
        else
        {
            stream_exhausted = true;
        }
    }

    return pt;
}

void resetPoints()
{
    if (!ensurePointsLoaded())
    {
        return;
    }
    current_point_idx = 0;
    ref_cords.size = 0;
    stream_exhausted = false;
}

std::size_t loadAllToRefCords()
{
    if (!ensurePointsLoaded())
    {
        return 0;
    }
    const std::size_t count = std::min(loaded_points.size(), MAX_CORDS_SIZE);
    std::copy_n(loaded_points.data(), count, ref_cords_buf);
    ref_cords.size = count;
    current_point_idx = 0;
    stream_exhausted = false;
    return ref_cords.size;
}

std::size_t getRefCordsSize()
{
    return ref_cords.size;
}

std::size_t getLoadedPointsCount()
{
    ensurePointsLoaded();
    return loaded_points.size();
}

enum class PhyButton : uint8_t {
    UP = BTN_UP,
    DOWN = BTN_DOWN,
    OK = BTN_OK,
    BACK = BTN_BACK,
    VIEW = BTN_VIEW,
    FN = BTN_FN
};

py::bytes getBuffer()
{
    const uint8_t* buf = u8g2_GetBufferPtr(&u8g2);
    const size_t size = 8u * u8g2_GetBufferTileWidth(&u8g2) * u8g2_GetBufferTileHeight(&u8g2);
    return py::bytes(reinterpret_cast<const char*>(buf), size);
}

void onButtonPressed(PhyButton button, DisplayController& display_controller_instance) {
    display_controller_instance.phy_button_pressed(static_cast<uint8_t>(button));
}

void onButtonIdPressed(uint8_t button_id, DisplayController& display_controller_instance) {
    display_controller_instance.phy_button_pressed(button_id);
}

PYBIND11_MODULE(Display, m, py::mod_gil_not_used()) {
    m.doc() = "Display module";

    set_brightness_level(&brightness_level);
    ensurePointsLoaded();

    m.def("getBuffer", &getBuffer, py::return_value_policy::reference, "A function that returns the buffer pointer");

    py::class_<Point>(m, "Point")
        .def(py::init<>())
        .def(py::init<int32_t, int32_t, uint32_t, int32_t>(),
             py::arg("x"), py::arg("y"), py::arg("t"), py::arg("headMot") = 0)
        .def_readwrite("x", &Point::x)
        .def_readwrite("y", &Point::y)
        .def_readwrite("t", &Point::t)
        .def_readwrite("headMot", &Point::headMot);

    py::enum_<PhyButton>(m, "PhyButton")
        .value("UP", PhyButton::UP)
        .value("DOWN", PhyButton::DOWN)
        .value("OK", PhyButton::OK)
        .value("BACK", PhyButton::BACK)
        .value("VIEW", PhyButton::VIEW)
        .value("FN", PhyButton::FN);

    m.def("onButtonPressed", &onButtonPressed, py::arg("button"), py::arg("display_controller_instance"), "A function that handles button presses");
    m.def("onButtonPressed", &onButtonIdPressed, py::arg("button"), py::arg("display_controller_instance"), "A function that handles button presses by ID");

    m.def(
        "feedNextPoint",
        &feedNextPoint,
        py::arg("display_controller_instance"),
        py::arg("loop") = true,
        "Appends the next pre-converted 10Hz Point to ref_cords and returns it");
    m.def("resetPoints", &resetPoints, "Resets the point stream and clears ref_cords");
    m.def("loadAllToRefCords", &loadAllToRefCords, "Loads all pre-converted points directly into ref_cords");
    m.def("getRefCordsSize", &getRefCordsSize, "Returns current ref_cords.size");
    m.def("getLoadedPointsCount", &getLoadedPointsCount, "Returns total number of preloaded points");

    py::class_<DisplayController>(m, "DisplayController")
        .def(py::init<>())
        .def("init", &DisplayController::init)
        .def("draw", &DisplayController::draw)
        .def("phy_button_pressed", &DisplayController::phy_button_pressed, py::arg("phy_button_id"));
}

#endif
