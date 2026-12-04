#pragma once

#include "enemy.hpp"

namespace biv {
	class Bomb : public Enemy {
		public:
			Bomb(const Coord& top_left, const int width, const int height);

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

		protected:
			void stand_on(Rect*) noexcept override;
	};
}
