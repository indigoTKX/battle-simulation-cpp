#include "MoveAction.hpp"

#include <System/Map.hpp>
#include <System/UnitManager.hpp>

#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/MarchStarted.hpp>
#include <IO/Events/UnitMoved.hpp>
#include <IO/System/EventLog.hpp>

#include <stdexcept>

namespace
{
	std::uint32_t stepToward(std::uint32_t current, std::uint32_t target)
	{
		if (current < target)
		{
			return current + 1;
		}
		if (current > target)
		{
			return current - 1;
		}
		return current;
	}
}

namespace sw
{
	MoveAction::MoveAction(
		const std::weak_ptr<Unit>& owner,
		const std::weak_ptr<const Map>& map,
		const std::weak_ptr<const UnitManager>& unitManager,
		const std::weak_ptr<EventLog>& log) :
				ActionComponent(owner, map, unitManager, log)
	{}

	void MoveAction::setTarget(Position target, std::uint64_t tick)
	{
		const auto owner = _owner.lock();
		const auto log = _log.lock();
		if (!owner || !log)
		{
			throw std::logic_error("Cannot start a march after its unit or log has expired");
		}

		_targetPos = target;
		_isMarching = true;
		const Position position = owner->getPosition();
		log->log(tick, io::MarchStarted{owner->getId(), position.x, position.y, target.x, target.y});
	}

	bool MoveAction::tryAct(std::uint64_t tick)
	{
		if (!_isMarching)
		{
			return false;
		}

		const auto owner = _owner.lock();
		const auto map = _map.lock();
		const auto unitManager = _unitManager.lock();
		const auto log = _log.lock();
		if (!owner || !map || !unitManager || !log)
		{
			return false;
		}

		const Position currentPos = owner->getPosition();
		if (currentPos == _targetPos)
		{
			_isMarching = false;
			log->log(tick, io::MarchEnded{owner->getId(), currentPos.x, currentPos.y});
			return false;
		}

		const Position next{stepToward(currentPos.x, _targetPos.x), stepToward(currentPos.y, _targetPos.y)};
		if (!map->contains(next) || !unitManager->occupantAt(next).expired())
		{
			return false;
		}

		owner->setPosition(next);
		log->log(tick, io::UnitMoved{owner->getId(), next.x, next.y});
		if (next == _targetPos)
		{
			_isMarching = false;
			log->log(tick, io::MarchEnded{owner->getId(), next.x, next.y});
		}
		return true;
	}
}
