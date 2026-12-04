#include "bomb.hpp"

using biv::Bomb;

Bomb::Bomb(const Coord& top_left, const int width, const int height) 
	: Enemy(top_left, width, height, 0) {}

// Бомба взрывается о любое препятствие: корабль, ящик или платформу над морем.
void Bomb::process_horizontal_static_collision(Rect* obj) noexcept {
	kill();
}

void Bomb::process_vertical_static_collision(Rect* obj) noexcept {
	kill();
}

void Bomb::stand_on(Rect* obj) noexcept {}
