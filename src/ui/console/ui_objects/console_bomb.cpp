#include "console_bomb.hpp"

using biv::ConsoleBomb;

ConsoleBomb::ConsoleBomb(const Coord& top_left, const int width, const int height) 
	: Bomb(top_left, width, height) {}

char ConsoleBomb::get_brush() const noexcept {
	return 'b';
}
