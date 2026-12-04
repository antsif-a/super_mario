#pragma once

#include "bombing_flyable_enemy.hpp"
#include "console_ui_obj_rect_adapter.hpp"

namespace biv {
	class ConsoleBombingFlyableEnemy 
		: public BombingFlyableEnemy, public ConsoleUIObjectRectAdapter {
		public:
			ConsoleBombingFlyableEnemy(
				const Coord& top_left, 
				const int width, const int height, 
				const int right_bound, const int amplitude,
				const int bomb_period,
				UIFactory* ui_factory
			);

			char get_brush() const noexcept override;
	};
}
