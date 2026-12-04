#include "bombing_flyable_enemy.hpp"

#include <cmath>

using biv::BombingFlyableEnemy;

BombingFlyableEnemy::BombingFlyableEnemy(
	const Coord& top_left, 
	const int width, const int height, 
	const int right_bound, const int amplitude,
	const int bomb_period,
	UIFactory* ui_factory
) : Enemy(top_left, width, height, 0.1f),
	Bombing(bomb_period),
	ui_factory(ui_factory),
	left_bound(top_left.x),
	right_bound(right_bound),
	origin_y(top_left.y),
	amplitude(amplitude) {}

void BombingFlyableEnemy::move_horizontally() noexcept {
	if (!is_active()) {
		return;
	}
	
	const float pos = top_left.x - get_map_offset();
	float next = pos + hspeed;
	if (next >= right_bound) {
		next = right_bound;
		hspeed = -hspeed;
	} else if (next <= left_bound) {
		next = left_bound;
		hspeed = -hspeed;
	}
	top_left.x += next - pos;
}

void BombingFlyableEnemy::move_vertically() noexcept {
	if (!is_active()) {
		Movable::move_vertically();
		return;
	}
	
	phase += 0.1f;
	top_left.y = origin_y + amplitude * std::sin(phase);
}

// ----------------------------------------------------------------------------
// 									PROTECTED
// ----------------------------------------------------------------------------
void BombingFlyableEnemy::drop_bomb() {
	// Сбитый враг больше не бомбит.
	if (!is_active()) {
		return;
	}
	// Бомба появляется прямо под серединой врага.
	ui_factory->create_bomb({top_left.x + width / 2, top_left.y + height}, 1, 1);
}

void BombingFlyableEnemy::stand_on(Rect* obj) noexcept {}
