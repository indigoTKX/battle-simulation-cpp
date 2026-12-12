#include "Health.hpp"

#include <algorithm>

namespace sw
{
	Health::Health(std::uint32_t maxHp) :
			_hp(maxHp),
			_maxHp(maxHp)
	{}

	void Health::takeDamage(std::uint32_t damage)
	{
		_hp -= std::min(_hp, damage);
	}
}
