#pragma once

#include "ActionComponent.hpp"

namespace sw
{
	class MeleeAttack final : public ActionComponent
	{
	private:
		static constexpr std::uint32_t MeleeRange = 1;

		std::uint32_t _damage;

	public:
		MeleeAttack(
			const std::weak_ptr<Unit>& owner,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log,
			std::uint32_t damage);

		bool TryAct(std::uint64_t tick) override;
	};
}
