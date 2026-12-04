#pragma once

#include "app.hpp"
#include "console_ui_factory.hpp"
#include "windows_control_settings.hpp"
#include "windows_keyboard.hpp"

namespace biv {

class WindowsConsoleApp : public App {
    WindowsControlSettings control_settings;
    WindowsKeyBoard keyboard;
    ConsoleUIFactory ui_factory;

public:
    explicit WindowsConsoleApp(Game& game);

    KeyBoard* get_keyboard() override;
    OSControlSettings* get_control_settings() override;
    std::chrono::nanoseconds get_frame_delay() const override;
    UIFactory* get_ui_factory() override;
};

}
