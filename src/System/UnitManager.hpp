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
		std::weak_ptr<const Map> _map;
		std::weak_ptr<EventLog> _log;
		std::vector<std::shared_ptr<Unit>> _units;

		void checkSpawnPosition(Position position) const;
		void checkIdAvailable(UnitId id) const;

	public:
		UnitManager(const std::weak_ptr<const Map>& map, const std::weak_ptr<EventLog>& log);
		UnitManager(const UnitManager&) = delete;
		UnitManager& operator=(const UnitManager&) = delete;

		const std::vector<std::shared_ptr<Unit>>& getUnits() const
		{
			return _units;
		}

		void spawnSwordsman(UnitId id, Position position, std::uint32_t hp, std::uint32_t strength);
		void spawnHunter(
			UnitId id,
			Position position,
			std::uint32_t hp,
			std::uint32_t strength,
			std::uint32_t agility,
			std::uint32_t range);

		std::weak_ptr<Unit> findById(UnitId id) const;
		std::weak_ptr<const Unit> occupantAt(Position position) const;
		std::vector<std::shared_ptr<Unit>> getUnitsInRange(
			Position center, std::uint32_t minRange, std::uint32_t maxRange) const;
		void removeDeadUnits();
	};
}
