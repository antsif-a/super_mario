#include "bombing.hpp"

using biv::Bombing;

Bombing::Bombing(const int bomb_period) 
	: bomb_period(bomb_period), frames_to_bomb(bomb_period) {}

// Вызывается каждый кадр: бомба сбрасывается раз в bomb_period кадров.
void Bombing::bomb() {
	if (--frames_to_bomb > 0) {
		return;
	}
	frames_to_bomb = bomb_period;
	drop_bomb();
}
