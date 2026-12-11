#pragma once

#include "ActionComponent.hpp"

#include <cstdint>

namespace sw
{
	class SwordsmanAttack final : public ActionComponent
	{
	private:
		[[maybe_unused]] std::uint32_t _strength;

	public:
		SwordsmanAttack(
			const std::weak_ptr<Unit>& owner,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log,
			std::uint32_t strength) :
				ActionComponent(owner, map, unitManager, log),
				_strength(strength)
		{}

		bool TryAct(std::uint64_t) override
		{
			// TODO
			return false;
		}
	};

	class HunterAttack final : public ActionComponent
	{
	private:
		[[maybe_unused]] std::uint32_t _strength;
		[[maybe_unused]] std::uint32_t _agility;
		[[maybe_unused]] std::uint32_t _range;

	public:
		HunterAttack(
			const std::weak_ptr<Unit>& owner,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log,
			std::uint32_t strength,
			std::uint32_t agility,
			std::uint32_t range) :
				ActionComponent(owner, map, unitManager, log),
				_strength(strength),
				_agility(agility),
				_range(range)
		{}

		bool TryAct(std::uint64_t) override
		{
			// TODO
			return false;
		}
	};
}
