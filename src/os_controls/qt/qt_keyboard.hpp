#pragma once

#include <QObject>
#include <QSet>
#include "keyboard.hpp"

namespace biv {
class QtKeyboard : public QObject, public KeyBoard {
    QSet<int> pressed;
    bool enabled = false;
    bool jump_pending = false;
    bool exit_pending = false;
protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
public:
    UserInput get_user_input() override;
    void on() override;
    void off() override;
};
}
