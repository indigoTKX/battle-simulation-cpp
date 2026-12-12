#include "Unit.hpp"

namespace sw
{
	bool Unit::tryAct(std::uint64_t tick)
	{
		if (_pendingRemoval)
		{
			return false;
		}

		for (const auto& action : _actions)
		{
			if (action->tryAct(tick))
			{
				return true;
			}
		}
		return false;
	}
}
