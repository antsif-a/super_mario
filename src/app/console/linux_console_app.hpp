#pragma once

#include "app.hpp"
#include "console_ui_factory.hpp"
#include "linux_control_settings.hpp"
#include "linux_keyboard.hpp"

namespace biv {

class LinuxConsoleApp : public App {
    LinuxControlSettings control_settings;
    LinuxKeyboard keyboard{};
    ConsoleUIFactory ui_factory;

public:
    LinuxConsoleApp(Game& game, int map_height, int map_width);

    KeyBoard* get_keyboard() override;
    OSControlSettings* get_control_settings() override;
    std::chrono::nanoseconds get_frame_delay() const override;
    UIFactory* get_ui_factory() override;
};

}
