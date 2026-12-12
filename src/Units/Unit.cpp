#include "Unit.hpp"

namespace sw
{
	bool Unit::TryAct(std::uint64_t tick)
	{
		for (const auto& action : std::views::reverse(_actions))
		{
			if (action->TryAct(tick))
			{
				return true;
			}
		}
		return false;
	}
}
