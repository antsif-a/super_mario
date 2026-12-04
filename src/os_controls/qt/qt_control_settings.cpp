#include "qt_control_settings.hpp"

biv::QtControlSettings::QtControlSettings(int& argc, char** argv)
    : application(argc, argv) {}

void biv::QtControlSettings::init() {
    // The existing game loop owns termination, rather than QApplication::exec().
    application.setQuitOnLastWindowClosed(false);
}

void biv::QtControlSettings::set_cursor_start_position() {}
