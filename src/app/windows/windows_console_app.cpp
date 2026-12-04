#include "windows_console_app.hpp"

namespace biv {

WindowsConsoleApp::WindowsConsoleApp(Game& game) : ui_factory(&game) {}

KeyBoard* WindowsConsoleApp::get_keyboard() {
    return &keyboard;
}

OSControlSettings* WindowsConsoleApp::get_control_settings() {
    return &control_settings;
}

std::chrono::nanoseconds WindowsConsoleApp::get_frame_delay() const {
    return std::chrono::milliseconds(10);
}

UIFactory* WindowsConsoleApp::get_ui_factory() {
    return &ui_factory;
}

}
