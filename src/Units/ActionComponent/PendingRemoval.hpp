#pragma once

#include "ActionComponent.hpp"

namespace sw
{
	class PendingRemoval final : public ActionComponent
	{
	public:
		PendingRemoval(
			const std::weak_ptr<Unit>& owner,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log) :
				ActionComponent(owner, map, unitManager, log)
		{}

		bool TryAct(std::uint64_t) override
		{
			// Consume the turn until the manager removes this unit at the next tick.
			return true;
		}
	};
}
