#pragma once

namespace biv {
	class Bombing {
		protected:
			const int bomb_period;
			int frames_to_bomb;

		protected:
			Bombing(const int bomb_period);

			virtual void drop_bomb() = 0;

		public:
			void bomb();
	};
}
