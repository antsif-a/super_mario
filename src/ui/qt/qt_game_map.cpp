#include "qt_game_map.hpp"

#include <algorithm>
#include <QPainter>

biv::QtGameMap::QtGameMap(int height, int width) : GameMap(height, width) {
    setWindowTitle("Super Mario");
    resize(width * QtUIObjectRectAdapter::CELL_WIDTH,
           height * QtUIObjectRectAdapter::CELL_HEIGHT);
    setMinimumSize(600, 180);
    setFocusPolicy(Qt::StrongFocus);
    QWidget::showMaximized();
    setFocus();
}

void biv::QtGameMap::add_obj(const Rect* obj, Sprite sprite, bool tiled,
                            const Collisionable* state) {
    objs.emplace_back(obj, sprite, tiled, state);
}

void biv::QtGameMap::remove_obj(const Rect* obj) {
    objs.erase(std::remove_if(objs.begin(), objs.end(),
        [obj](const QtUIObjectRectAdapter& view) { return view.get_rect() == obj; }), objs.end());
}

void biv::QtGameMap::remove_objs() { objs.clear(); }
void biv::QtGameMap::clear() noexcept { update(); }
void biv::QtGameMap::refresh() noexcept { update(); }
void biv::QtGameMap::show() const noexcept {
    const_cast<QtGameMap*>(this)->repaint();
}

void biv::QtGameMap::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.fillRect(QWidget::rect(), QColor("#6b9eff"));
    const int map_width = GameMap::width * QtUIObjectRectAdapter::CELL_WIDTH;
    const int map_height = GameMap::height * QtUIObjectRectAdapter::CELL_HEIGHT;
    const double scale = std::min(double(QWidget::width()) / map_width,
                                  double(QWidget::height()) / map_height);
    const double offset_y = (QWidget::height() - map_height * scale) / 2;
    const int water_top = (GameMap::height - 3) * QtUIObjectRectAdapter::CELL_HEIGHT;
    const double water_surface = offset_y + water_top * scale;
    painter.fillRect(QRectF(0, water_surface, QWidget::width(),
                           QWidget::height() - water_surface), QColor("#225bce"));
    painter.fillRect(QRectF(0, water_surface, QWidget::width(), 3 * scale),
                     QColor("#b9efff"));
    painter.translate((QWidget::width() - map_width * scale) / 2, offset_y);
    painter.scale(scale, scale);
    painter.fillRect(0, 0, map_width, map_height, QColor("#6b9eff"));
    painter.fillRect(0, water_top, map_width, map_height - water_top, QColor("#225bce"));
    painter.fillRect(0, water_top, map_width, 3, QColor("#b9efff"));
    for (const auto& obj : objs) obj.draw(painter);
}
