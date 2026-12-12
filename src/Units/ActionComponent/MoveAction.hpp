#pragma once

#include "ActionComponent.hpp"

#include <System/Position.hpp>

namespace sw
{
	class MoveAction final : public ActionComponent
	{
	private:
		Position _targetPos{};
		bool _isMarching = false;

	public:
		MoveAction(
			const std::weak_ptr<Unit>& owner,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log);
		void setTarget(Position target, std::uint64_t tick);
		bool tryAct(std::uint64_t tick) override;
	};
}
