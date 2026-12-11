#pragma once

#include <Units/Unit.hpp>

#include <memory>
#include <vector>

namespace sw
{
	class Map;
	class EventLog;

	class UnitManager : public std::enable_shared_from_this<UnitManager>
	{
	private:
		std::vector<std::shared_ptr<Unit>> _units;

		void checkIdAvailable(UnitId id) const;

	public:
		UnitManager() = default;
		UnitManager(const UnitManager&) = delete;
		UnitManager& operator=(const UnitManager&) = delete;

		const std::vector<std::shared_ptr<Unit>>& getUnits() const
		{
			return _units;
		}

		void clear();
		void spawnSwordsman(
			UnitId id,
			Position position,
			std::uint32_t hp,
			std::uint32_t strength,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<EventLog>& log);
		void spawnHunter(
			UnitId id,
			Position position,
			std::uint32_t hp,
			std::uint32_t strength,
			std::uint32_t agility,
			std::uint32_t range,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<EventLog>& log);

		std::weak_ptr<Unit> findById(UnitId id) const;
		std::weak_ptr<const Unit> occupantAt(Position position) const;
	};
}
