#include "AttackUtils.hpp"

#include "PendingRemoval.hpp"

#include <Units/Components/Health.hpp>
#include <Units/Unit.hpp>

#include <IO/Events/UnitAttacked.hpp>
#include <IO/Events/UnitDied.hpp>
#include <IO/System/EventLog.hpp>

#include <random>

namespace sw
{
	bool tryAttackRandomTarget(
		const Unit& attacker,
		std::vector<std::shared_ptr<Unit>> targets,
		std::uint32_t damage,
		EventLog& log,
		std::uint64_t tick)
	{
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
		health->takeDamage(damage);
		log.log(tick, io::UnitAttacked{attacker.getId(), target->getId(), damage, health->getHp()});

		if (!health->isAlive())
		{
			target->addAction<PendingRemoval>();
			log.log(tick, io::UnitDied{target->getId()});
		}
		return true;
	}
}
