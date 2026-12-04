#include <cstdlib>
#include <iostream>
#include <QApplication>
#include <QKeyEvent>
#include <QImage>
#include "qt_keyboard.hpp"
#include "qt_ui_factory.hpp"
#include "first_level.hpp"

static void check(bool condition, const char* message) {
    if (!condition) { std::cerr << message << '\n'; std::exit(1); }
}

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);
    biv::Game game;
    biv::QtUIFactory factory(&game);
    auto* map = static_cast<biv::QtGameMap*>(factory.get_game_map(30, 200));
    biv::FirstLevel level(&factory);
    QApplication::processEvents();
    // Use a known viewport for the pixel-coordinate checks below.
    map->showNormal();
    map->resize(1200, 300);
    QApplication::processEvents();
    biv::QtKeyboard keyboard;
    keyboard.on();
    auto key = [map](QEvent::Type type, int code, bool repeat = false) {
        QKeyEvent event(type, code, Qt::NoModifier, QString(), repeat);
        QApplication::sendEvent(map, &event);
    };
    using biv::UserInput;
    key(QEvent::KeyPress, Qt::Key_D);
    check(keyboard.get_user_input() == UserInput::MAP_LEFT, "D moves map left");
    check(keyboard.get_user_input() == UserInput::MAP_LEFT, "held movement persists");
    key(QEvent::KeyRelease, Qt::Key_D, true);
    check(keyboard.get_user_input() == UserInput::MAP_LEFT, "ignore autorepeat releases");
    key(QEvent::KeyPress, Qt::Key_Space);
    check(keyboard.get_user_input() == UserInput::MARIO_JUMP, "jump while moving");
    check(keyboard.get_user_input() == UserInput::MAP_LEFT, "resume held movement");
    key(QEvent::KeyRelease, Qt::Key_D);
    check(keyboard.get_user_input() == UserInput::NO_INPUT, "release stops movement");
    key(QEvent::KeyPress, Qt::Key_A);
    key(QEvent::KeyPress, Qt::Key_D);
    check(keyboard.get_user_input() == UserInput::NO_INPUT, "opposite keys cancel");
    key(QEvent::KeyRelease, Qt::Key_D);
    check(keyboard.get_user_input() == UserInput::MAP_RIGHT, "A moves map right");
    QEvent focus_out(QEvent::FocusOut);
    QApplication::sendEvent(map, &focus_out);
    check(keyboard.get_user_input() == UserInput::NO_INPUT, "focus loss clears held keys");
    key(QEvent::KeyPress, Qt::Key_Right);
    keyboard.off();
    keyboard.on();
    check(keyboard.get_user_input() == UserInput::NO_INPUT, "restart clears held keys");
    for (const char* name : {"mario", "brick", "question", "used", "ground", "platform",
                             "enemy", "flyer", "jumper", "bomber", "bomb", "coin"}) {
        check(!QPixmap(QString(":/sprites/%1.png").arg(name)).isNull(), "embedded sprite loads");
    }
    map->refresh();
    map->show();
    auto image = map->grab().toImage();
    check(image.pixelColor(0, 0) == QColor("#6b9eff"), "sky rendered");
    // Original sprites can have transparent corners; inspect the tile interior.
    check(image.pixelColor(195, 165) != QColor("#6b9eff"), "question block rendered");
    check(image.pixelColor(0, image.height() - 10) == QColor("#225bce"), "water rendered");
    for (int restart = 0; restart < 3; ++restart) {
        level.restart();
        factory.create_jumpable_enemy({10, 5}, 3, 2);
        factory.create_moving_platform({20, 18}, 10, 2, 40);
        factory.create_money({30, 5}, 3, 2);
        factory.create_bomb({30, 40}, 1, 1);
        factory.remove_exploded_bombs();
        for (int frame = 0; frame < 100; ++frame) {
            game.drop_bombs();
            game.move_objs_horizontally();
            game.check_horizontally_static_collisions();
            game.move_objs_vertically();
            game.check_mario_collision();
            game.check_vertically_static_collisions();
            factory.remove_exploded_bombs();
            map->refresh();
            map->show();
        }
    }
    key(QEvent::KeyPress, Qt::Key_Escape);
    check(keyboard.get_user_input() == UserInput::EXIT, "escape exits");
    keyboard.off();
    biv::QtKeyboard close_keyboard;
    close_keyboard.on();
    map->close();
    check(close_keyboard.get_user_input() == UserInput::EXIT, "window close exits");
    close_keyboard.off();
    factory.clear_data();
    factory.clear_data();
    std::cout << "Qt backend checks passed\n";
}
