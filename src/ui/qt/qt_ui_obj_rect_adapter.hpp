#pragma once

#include <QPainter>
#include <QPixmap>
#include "rect.hpp"
#include "collisionable.hpp"

namespace biv {
enum class Sprite { MARIO, BRICK, QUESTION, GROUND, PLATFORM, ENEMY,
                    FLYER, JUMPER, BOMBER, BOMB, COIN };

// A view of model interfaces; never derives from a concrete game object.
class QtUIObjectRectAdapter {
    const Rect* rect;
    const Collisionable* state;
    Sprite sprite;
    bool tiled;
    QPixmap image;
    QPixmap empty_box;
public:
    static constexpr int CELL_WIDTH = 6;
    // Level blocks occupy 5 columns by 3 rows: both map to 30 pixels.
    static constexpr int CELL_HEIGHT = 10;
    QtUIObjectRectAdapter(const Rect* rect, Sprite sprite, bool tiled,
                          const Collisionable* state = nullptr);
    const Rect* get_rect() const { return rect; }
    void draw(QPainter& painter) const;
};
}
