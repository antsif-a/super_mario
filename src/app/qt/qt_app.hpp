#pragma once

#include "app.hpp"
#include "qt_control_settings.hpp"
#include "qt_keyboard.hpp"
#include "qt_ui_factory.hpp"

namespace biv {
    class QtApp : public App {
        QtControlSettings control_settings;
        QtKeyboard keyboard;
        QtUIFactory ui_factory;

    public:
        QtApp(Game& game, int& argc, char** argv);

        KeyBoard* get_keyboard() override;
        OSControlSettings* get_control_settings() override;
        std::chrono::nanoseconds get_frame_delay() const override;
        UIFactory* get_ui_factory() override;
    };
}
