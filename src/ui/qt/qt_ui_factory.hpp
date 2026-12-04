#pragma once

#include "bomb.hpp"
#include "bombing_flyable_enemy.hpp"
#include "box.hpp"
#include "walking_enemy.hpp"
#include "flyable_enemy.hpp"
#include "full_box.hpp"
#include "qt_game_map.hpp"
#include "jumpable_enemy.hpp"
#include "mario.hpp"
#include "money.hpp"
#include "moving_platform.hpp"
#include "ship.hpp"
#include "ui_factory.hpp"

namespace biv {
	class QtUIFactory : public UIFactory {
		private:
			QtGameMap* game_map = nullptr;
			std::vector<Box*> boxes;
			std::vector<FullBox*> full_boxes;
			std::vector<MovingPlatform*> moving_platforms;
			std::vector<Ship*> ships;
			Mario* mario = nullptr;
			std::vector<WalkingEnemy*> enemies;
			std::vector<FlyableEnemy*> flyable_enemies;
			std::vector<JumpableEnemy*> jumpable_enemies;
			std::vector<BombingFlyableEnemy*> bombing_flyable_enemies;
			std::vector<Bomb*> bombs;
			std::vector<Money*> moneys;

		public:
			QtUIFactory(Game* game);
			~QtUIFactory();
			QtUIFactory(const QtUIFactory&) = delete;
			QtUIFactory& operator=(const QtUIFactory&) = delete;
			
			void clear_data() override;
			void create_bomb(
				const Coord& top_left, const int width, const int height
			) override;
			void create_bombing_flyable_enemy(
				const Coord& top_left, const int width, const int height,
				const int right_bound, const int amplitude,
				const int bomb_period
			) override;
			void create_box(
				const Coord& top_left, const int width, const int height
			) override;
			void create_enemy(
				const Coord& top_left, const int width, const int height
			) override;
			void create_flyable_enemy(
				const Coord& top_left, const int width, const int height,
				const int right_bound, const int amplitude
			) override;
			void create_jumpable_enemy(
				const Coord& top_left, const int width, const int height
			) override;
			void create_full_box(
				const Coord& top_left, const int width, const int height
			) override;
			void create_mario(
				const Coord& top_left, const int width, const int height
			) override;
			void create_money(
				const Coord& top_left, const int width, const int height
			) override;
			void create_moving_platform(
				const Coord& top_left, const int width, const int height,
				const int right_bound
			) override;
			void create_ship(
				const Coord& top_left, const int width, const int height
			) override;
			GameMap* get_game_map(const int height, const int width) override;
			Mario* get_mario() override;
			void remove_exploded_bombs() override;
	};
}
