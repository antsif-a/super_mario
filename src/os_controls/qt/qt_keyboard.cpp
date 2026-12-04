#include "qt_keyboard.hpp"

#include <QApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QWidget>

using biv::QtKeyboard;

void QtKeyboard::on() {
    pressed.clear();
    jump_pending = false;
    enabled = true;
    qApp->installEventFilter(this);
}

void QtKeyboard::off() {
    enabled = false;
    pressed.clear();
    jump_pending = false;
    qApp->removeEventFilter(this);
}

bool QtKeyboard::eventFilter(QObject* watched, QEvent* event) {
    if (!enabled) return false;
    if (event->type() == QEvent::Close) {
        auto* widget = qobject_cast<QWidget*>(watched);
        if (widget && widget->isWindow()) exit_pending = true;
    }
    if (event->type() == QEvent::ApplicationDeactivate ||
        event->type() == QEvent::WindowDeactivate || event->type() == QEvent::FocusOut) {
        pressed.clear();
        jump_pending = false;
    }
    if (event->type() != QEvent::KeyPress && event->type() != QEvent::KeyRelease)
        return false;
    auto* key = static_cast<QKeyEvent*>(event);
    const int code = key->key();
    if (code != Qt::Key_A && code != Qt::Key_D && code != Qt::Key_Left &&
        code != Qt::Key_Right && code != Qt::Key_Space && code != Qt::Key_Q &&
        code != Qt::Key_Escape) return false;
    if (key->isAutoRepeat()) return true;
    if (event->type() == QEvent::KeyRelease) {
        pressed.remove(code);
    } else {
        if (code == Qt::Key_Space && !pressed.contains(code)) jump_pending = true;
        if (code == Qt::Key_Q || code == Qt::Key_Escape) exit_pending = true;
        pressed.insert(code);
    }
    return true;
}

biv::UserInput QtKeyboard::get_user_input() {
    // Pump native Qt events on the GUI thread without replacing the game loop.
    QApplication::processEvents();
    if (exit_pending) return UserInput::EXIT;
    if (!enabled) return UserInput::NO_INPUT;
    // The interface returns one command per frame: jumping takes one frame,
    // then held movement resumes without waiting for OS key repeat.
    if (jump_pending) {
        jump_pending = false;
        return UserInput::MARIO_JUMP;
    }
    const bool left = pressed.contains(Qt::Key_A) || pressed.contains(Qt::Key_Left);
    const bool right = pressed.contains(Qt::Key_D) || pressed.contains(Qt::Key_Right);
    if (left != right) return left ? UserInput::MAP_RIGHT : UserInput::MAP_LEFT;
    return UserInput::NO_INPUT;
}
