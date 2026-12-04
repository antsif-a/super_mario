#include "qt_ui_factory.hpp"

using biv::QtUIFactory;

QtUIFactory::QtUIFactory(Game* game) : UIFactory(game) {}

QtUIFactory::~QtUIFactory() {
	clear_data();
	delete game_map;
}

void QtUIFactory::clear_data() {
	game->remove_objs();
	if (game_map) game_map->remove_objs();
	delete mario;
	mario = nullptr;
	for (auto* obj : boxes) delete obj;
	boxes.clear();
	for (auto* obj : full_boxes) delete obj;
	full_boxes.clear();
	for (auto* obj : moving_platforms) delete obj;
	moving_platforms.clear();
	for (auto* obj : ships) delete obj;
	ships.clear();
	for (auto* obj : enemies) delete obj;
	enemies.clear();
	for (auto* obj : flyable_enemies) delete obj;
	flyable_enemies.clear();
	for (auto* obj : jumpable_enemies) delete obj;
	jumpable_enemies.clear();
	for (auto* obj : bombing_flyable_enemies) delete obj;
	bombing_flyable_enemies.clear();
	for (auto* obj : bombs) delete obj;
	bombs.clear();
	for (auto* obj : moneys) delete obj;
	moneys.clear();
}

void QtUIFactory::create_bomb(
	const Coord& top_left, const int width, const int height
) {
	Bomb* bomb = new Bomb(top_left, width, height);
	bombs.push_back(bomb);
	game->add_map_movable(bomb);
	game->add_movable(bomb);
	game->add_collisionable(bomb);
	game_map->add_obj(bomb, Sprite::BOMB, false, bomb);
}

void QtUIFactory::create_bombing_flyable_enemy(
	const Coord& top_left, 
	const int width, const int height,
	const int right_bound, const int amplitude,
	const int bomb_period
) {
	BombingFlyableEnemy* enemy = new BombingFlyableEnemy(
		top_left, width, height, right_bound, amplitude, bomb_period, this
	);
	bombing_flyable_enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game->add_bombing(enemy);
	game_map->add_obj(enemy, Sprite::BOMBER, false, enemy);
}

void QtUIFactory::create_box(
	const Coord& top_left, const int width, const int height
) {
	Box* box = new Box(top_left, width, height);
	boxes.push_back(box);
	game->add_map_movable(box);
	game->add_static_obj(box);
	game_map->add_obj(box, Sprite::BRICK, true);
}

void QtUIFactory::create_enemy(
	const Coord& top_left, const int width, const int height
) {
	WalkingEnemy* enemy = new WalkingEnemy(top_left, width, height);
	enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game_map->add_obj(enemy, Sprite::ENEMY, false, enemy);
}

void QtUIFactory::create_flyable_enemy(
	const Coord& top_left, 
	const int width, const int height,
	const int right_bound, const int amplitude
) {
	FlyableEnemy* enemy = 
		new FlyableEnemy(top_left, width, height, right_bound, amplitude);
	flyable_enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game_map->add_obj(enemy, Sprite::FLYER, false, enemy);
}

void QtUIFactory::create_jumpable_enemy(
	const Coord& top_left, const int width, const int height
) {
	JumpableEnemy* enemy = new JumpableEnemy(top_left, width, height);
	jumpable_enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game_map->add_obj(enemy, Sprite::JUMPER, false, enemy);
}

void QtUIFactory::create_full_box(
	const Coord& top_left, const int width, const int height
) {
	FullBox* full_box = new FullBox(top_left, width, height, this);
	full_boxes.push_back(full_box);
	game->add_collisionable(full_box);
	game->add_map_movable(full_box);
	game->add_static_obj(full_box);
	game_map->add_obj(full_box, Sprite::QUESTION, true, full_box);
}

void QtUIFactory::create_mario(
	const Coord& top_left, const int width, const int height
) {
	game->remove_collisionable(mario);
	game->remove_movable(mario);
	game->remove_mario();
	game_map->remove_obj(mario);
	delete mario;
	mario = nullptr;
	
	mario = new Mario(top_left, width, height);
	game->add_collisionable(mario);
	game->add_movable(mario);
	game->add_mario(mario);
	game_map->add_obj(mario, Sprite::MARIO, false, mario);
}

void QtUIFactory::create_money(
	const Coord& top_left, const int width, const int height
) {
	Money* money = new Money(top_left, width, height);
	moneys.push_back(money);
	game->add_map_movable(money);
	game->add_movable(money);
	game->add_collisionable(money);
	game_map->add_obj(money, Sprite::COIN, false, money);
}

void QtUIFactory::create_moving_platform(
	const Coord& top_left, 
	const int width, const int height,
	const int right_bound
) {
	MovingPlatform* platform = 
		new MovingPlatform(top_left, width, height, right_bound, mario);
	moving_platforms.push_back(platform);
	game->add_map_movable(platform);
	game->add_movable(platform);
	game->add_static_obj(platform);
	game_map->add_obj(platform, Sprite::PLATFORM, true);
}

void QtUIFactory::create_ship(
	const Coord& top_left, const int width, const int height
) {
	Ship* ship = new Ship(top_left, width, height);
	ships.push_back(ship);
	game->add_map_movable(ship);
	game->add_static_obj(ship);
	game_map->add_obj(ship, Sprite::GROUND, true);
}

biv::GameMap* QtUIFactory::get_game_map(const int height, const int width) {
	if (game_map == nullptr) {
		game_map = new QtGameMap(height, width);
	}
	return game_map;
}

biv::Mario* QtUIFactory::get_mario() {
	return mario;
}

// Бомба исчезает, если взорвалась о препятствие, была сбита Марио
// или упала в море.
void QtUIFactory::remove_exploded_bombs() {
	for (int i = 0; i < bombs.size(); i++) {
		Bomb* bomb = bombs[i];
		if (bomb->is_active() && !game_map->is_below_map(bomb->get_top())) {
			continue;
		}
		game->remove_collisionable(bomb);
		game->remove_map_movable(bomb);
		game->remove_movable(bomb);
		game_map->remove_obj(bomb);
		delete bomb;
		
		bombs[i] = bombs.back();
		bombs.pop_back();
		i--;
	}
}
