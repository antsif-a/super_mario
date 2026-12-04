#include "console_bombing_flyable_enemy.hpp"

using biv::ConsoleBombingFlyableEnemy;

ConsoleBombingFlyableEnemy::ConsoleBombingFlyableEnemy(
	const Coord& top_left, 
	const int width, const int height, 
	const int right_bound, const int amplitude,
	const int bomb_period,
	UIFactory* ui_factory
) : BombingFlyableEnemy(
		top_left, width, height, right_bound, amplitude, bomb_period, ui_factory
	) {}

char ConsoleBombingFlyableEnemy::get_brush() const noexcept {
	return 'B';
}
