#pragma once

#include <QApplication>
#include "os_control_settings.hpp"

namespace biv {
class QtControlSettings : public OSControlSettings {
    QApplication application;
public:
    QtControlSettings(int& argc, char** argv);
    void init() override;
    void set_cursor_start_position() override;
};
}
