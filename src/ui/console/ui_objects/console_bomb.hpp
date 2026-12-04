#pragma once

#include "bomb.hpp"
#include "console_ui_obj_rect_adapter.hpp"

namespace biv {
	class ConsoleBomb : public Bomb, public ConsoleUIObjectRectAdapter {
		public:
			ConsoleBomb(const Coord& top_left, const int width, const int height);

			char get_brush() const noexcept override;
	};
}
