#pragma once

#include "ActionComponent.hpp"

#include <cstdint>

namespace sw
{
	class RangedAttack final : public ActionComponent
	{
	private:
		static constexpr std::uint32_t MinRange = 2;

		std::uint32_t _damage;
		std::uint32_t _range;

	public:
		RangedAttack(
			const std::weak_ptr<Unit>& owner,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log,
			std::uint32_t damage,
			std::uint32_t range);

		bool tryAct(std::uint64_t tick) override;
	};
}
