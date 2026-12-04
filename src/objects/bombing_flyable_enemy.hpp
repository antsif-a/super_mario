#pragma once

#include "bombing.hpp"
#include "enemy.hpp"
#include "ui_factory.hpp"

namespace biv {
	class BombingFlyableEnemy : public Enemy, public Bombing {
		protected:
			UIFactory* ui_factory;
			const float left_bound;
			const float right_bound;
			const float origin_y;
			const float amplitude;
			float phase = 0;

		public:
			BombingFlyableEnemy(
				const Coord& top_left, 
				const int width, const int height, 
				const int right_bound, const int amplitude,
				const int bomb_period,
				UIFactory* ui_factory
			);

			void move_horizontally() noexcept override;
			void move_vertically() noexcept override;

		protected:
			void drop_bomb() override;
			void stand_on(Rect*) noexcept override;
	};
}
