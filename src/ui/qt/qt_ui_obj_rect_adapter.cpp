#include "qt_ui_obj_rect_adapter.hpp"

namespace {
QPixmap load_sprite(const char* name, const QSize& size) {
    return QPixmap(QString(":/sprites/%1.png").arg(name)).scaled(
        size, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}
}

biv::QtUIObjectRectAdapter::QtUIObjectRectAdapter(
    const Rect* rect, Sprite sprite, bool tiled, const Collisionable* state)
    : rect(rect), state(state), sprite(sprite), tiled(tiled) {
    const char* names[] = {"mario", "brick", "question", "ground", "platform",
                          "enemy", "flyer", "jumper", "bomber", "bomb", "coin"};
    // Sizes are fixed per sprite, independent of an object's supplied dimensions.
    QSize size(3 * CELL_WIDTH, 2 * CELL_HEIGHT);
    if (tiled) size = QSize(5 * CELL_WIDTH, 3 * CELL_HEIGHT);
    if (sprite == Sprite::MARIO) size = QSize(3 * CELL_WIDTH, 3 * CELL_HEIGHT);
    if (sprite == Sprite::BOMB) size = QSize(CELL_WIDTH, CELL_HEIGHT);
    image = load_sprite(names[static_cast<int>(sprite)], size);
    if (sprite == Sprite::QUESTION) empty_box = load_sprite("used", size);
}

void biv::QtUIObjectRectAdapter::draw(QPainter& painter) const {
    if (state && !state->is_active() && sprite != Sprite::QUESTION) return;
    const QPixmap& texture = state && !state->is_active() ? empty_box : image;
    const QRect area(rect->get_left() * CELL_WIDTH, rect->get_top() * CELL_HEIGHT,
        (rect->get_right() - rect->get_left()) * CELL_WIDTH,
        rect->get_height() * CELL_HEIGHT);
    if (tiled) {
        // Repeat fixed-size tiles; clip partial edge tiles instead of stretching.
        painter.drawTiledPixmap(area, texture);
    } else {
        painter.drawPixmap(area.center().x() - texture.width() / 2,
                           area.bottom() + 1 - texture.height(), texture);
    }
}
