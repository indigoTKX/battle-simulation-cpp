#pragma once

#include <cstdint>
#include <memory>
#include <vector>

namespace sw
{
	class Unit;
	class EventLog;

	bool tryAttackRandomTarget(
		const Unit& attacker,
		std::vector<std::shared_ptr<Unit>> targets,
		std::uint32_t damage,
		EventLog& log,
		std::uint64_t tick);
}
