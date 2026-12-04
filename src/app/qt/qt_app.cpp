#include "qt_app.hpp"

namespace biv {
    QtApp::QtApp(Game& game, int& argc, char** argv)
        : control_settings(argc, argv), ui_factory(&game) {}

    KeyBoard* QtApp::get_keyboard() {
        return &keyboard;
    }

    OSControlSettings* QtApp::get_control_settings() {
        return &control_settings;
    }

    std::chrono::nanoseconds QtApp::get_frame_delay() const {
        return std::chrono::nanoseconds(16'666'667); // 60 FPS
    }

    UIFactory* QtApp::get_ui_factory() {
        return &ui_factory;
    }
}
