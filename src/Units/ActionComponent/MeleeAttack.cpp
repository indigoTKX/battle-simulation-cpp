#include "MeleeAttack.hpp"

#include "PendingRemoval.hpp"

#include <System/UnitManager.hpp>
#include <Units/Components/Health.hpp>

#include <IO/Events/UnitAttacked.hpp>
#include <IO/Events/UnitDied.hpp>
#include <IO/System/EventLog.hpp>

#include <random>

namespace sw
{
	MeleeAttack::MeleeAttack(
		const std::weak_ptr<Unit>& owner,
		const std::weak_ptr<const Map>& map,
		const std::weak_ptr<const UnitManager>& unitManager,
		const std::weak_ptr<EventLog>& log,
		std::uint32_t damage) :
			ActionComponent(owner, map, unitManager, log),
			_damage(damage)
	{}

	bool MeleeAttack::TryAct(std::uint64_t tick)
	{
		const auto owner = _owner.lock();
		const auto unitManager = _unitManager.lock();
		const auto log = _log.lock();
		if (!owner || !unitManager || !log || _damage == 0)
		{
			return false;
		}

		auto targets = unitManager->getUnitsInRange(owner->getPosition(), 1, 1);
		std::erase_if(targets, [](const std::shared_ptr<Unit>& unit)
		{
			const auto* health = unit->findComponent<Health>();
			return !health || !health->isAlive();
		});
		if (targets.empty())
		{
			return false;
		}

		static std::mt19937 generator{std::random_device{}()};
		std::uniform_int_distribution<std::size_t> pick(0, targets.size() - 1);
		const auto& target = targets[pick(generator)];

		auto* health = target->findComponent<Health>();
		health->takeDamage(_damage);
		log->log(tick, io::UnitAttacked{owner->getId(), target->getId(), _damage, health->getHp()});

		if (!health->isAlive())
		{
			target->addAction<PendingRemoval>();
			log->log(tick, io::UnitDied{target->getId()});
		}
		return true;
	}
}
