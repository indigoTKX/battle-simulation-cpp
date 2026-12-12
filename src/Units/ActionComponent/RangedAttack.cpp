#include "RangedAttack.hpp"

#include "AttackUtils.hpp"

#include <System/UnitManager.hpp>

#include <utility>

namespace sw
{
	RangedAttack::RangedAttack(
		const std::weak_ptr<Unit>& owner,
		const std::weak_ptr<const Map>& map,
		const std::weak_ptr<const UnitManager>& unitManager,
		const std::weak_ptr<EventLog>& log,
		std::uint32_t damage,
		std::uint32_t range) :
			ActionComponent(owner, map, unitManager, log),
			_damage(damage),
			_range(range)
	{}

	bool RangedAttack::tryAct(std::uint64_t tick)
	{
		const auto owner = _owner.lock();
		const auto unitManager = _unitManager.lock();
		const auto log = _log.lock();
		if (!owner || !unitManager || !log || _damage == 0 || _range < MinRange)
		{
			return false;
		}

		auto possibleTargets = unitManager->getUnitsInRange(owner->getPosition(), MinRange, _range);
		return tryAttackRandomTarget(*owner, std::move(possibleTargets), _damage, *log, tick);
	}
}
