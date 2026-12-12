#pragma once

#include <cstdint>
#include <memory>

namespace sw
{
	class Unit;
	class Map;
	class UnitManager;
	class EventLog;

	class ActionComponent
	{
	protected:
		std::weak_ptr<Unit> _owner;

		std::weak_ptr<const Map> _map;
		std::weak_ptr<const UnitManager> _unitManager;
		std::weak_ptr<EventLog> _log;

		ActionComponent(
			const std::weak_ptr<Unit>& owner,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log);

	public:
		virtual ~ActionComponent() = default;
		virtual bool tryAct(std::uint64_t tick) = 0;
	};
}
