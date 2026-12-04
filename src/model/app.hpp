#pragma once

#include <chrono>

namespace biv {

class KeyBoard;
class OSControlSettings;
class UIFactory;

class App {
public:
    virtual ~App() = default;

    virtual KeyBoard* get_keyboard() = 0;
    virtual OSControlSettings* get_control_settings() = 0;
    virtual std::chrono::nanoseconds get_frame_delay() const = 0;
    virtual UIFactory* get_ui_factory() = 0;
};

}
