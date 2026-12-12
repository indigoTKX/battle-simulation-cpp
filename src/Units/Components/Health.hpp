#pragma once

#include <cstdint>

namespace sw
{
	class Health
	{
	private:
		std::uint32_t _hp;
		std::uint32_t _maxHp;

	public:
		explicit Health(std::uint32_t maxHp);

		std::uint32_t getHp() const
		{
			return _hp;
		}

		std::uint32_t getMaxHp() const
		{
			return _maxHp;
		}

		bool isAlive() const
		{
			return _hp > 0;
		}

		void takeDamage(std::uint32_t damage);
	};
}
