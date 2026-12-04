#include "linux_console_app.hpp"

namespace biv {

LinuxConsoleApp::LinuxConsoleApp(Game& game, int map_height, int map_width)
    : control_settings(map_height, map_width), ui_factory(&game) {}

KeyBoard* LinuxConsoleApp::get_keyboard() {
    return &keyboard;
}

OSControlSettings* LinuxConsoleApp::get_control_settings() {
    return &control_settings;
}

std::chrono::nanoseconds LinuxConsoleApp::get_frame_delay() const {
    return std::chrono::milliseconds(50);
}

UIFactory* LinuxConsoleApp::get_ui_factory() {
    return &ui_factory;
}

}
