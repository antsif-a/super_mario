#pragma once

#include <vector>
#include <QWidget>
#include "game_map.hpp"
#include "qt_ui_obj_rect_adapter.hpp"

namespace biv {
class QtGameMap : public QWidget, public GameMap {
    std::vector<QtUIObjectRectAdapter> objs;
protected:
    void paintEvent(QPaintEvent*) override;
public:
    QtGameMap(int height, int width);
    void add_obj(const Rect* obj, Sprite sprite, bool tiled,
                 const Collisionable* state = nullptr);
    void remove_obj(const Rect* obj);
    void remove_objs() override;
    void clear() noexcept override;
    void refresh() noexcept override;
    void show() const noexcept override;
};
}
