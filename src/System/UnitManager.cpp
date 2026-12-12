#include "UnitManager.hpp"

#include "Map.hpp"

#include <Units/ActionComponent/AttackActions.hpp>
#include <Units/ActionComponent/MoveAction.hpp>

#include <algorithm>
#include <string>

namespace sw
{
	UnitManager::UnitManager(const std::weak_ptr<const Map>& map, const std::weak_ptr<EventLog>& log) :
			_map(map),
			_log(log)
	{}

	void UnitManager::spawnSwordsman(UnitId id, Position position, std::uint32_t hp, std::uint32_t strength)
	{
		checkSpawnPosition(position);
		checkIdAvailable(id);
		auto unit = std::make_shared<Unit>(id, position, _map, weak_from_this(), _log);
		unit->addComponent(Health{hp});
		unit->addAction<SwordsmanAttack>(strength);
		unit->addAction<MoveAction>();
		_units.push_back(std::move(unit));
	}

	void UnitManager::spawnHunter(
		UnitId id,
		Position position,
		std::uint32_t hp,
		std::uint32_t strength,
		std::uint32_t agility,
		std::uint32_t range)
	{
		checkSpawnPosition(position);
		checkIdAvailable(id);
		auto unit = std::make_shared<Unit>(id, position, _map, weak_from_this(), _log);
		unit->addComponent(Health{hp});
		unit->addAction<HunterAttack>(strength, agility, range);
		unit->addAction<MoveAction>();
		_units.push_back(std::move(unit));
	}

	void UnitManager::checkSpawnPosition(Position position) const
	{
		const auto map = _map.lock();
		if (!map)
		{
			throw std::runtime_error("Cannot spawn a unit without a map");
		}
		if (!map->contains(position))
		{
			throw std::runtime_error("Spawn position is outside the map");
		}
		if (!occupantAt(position).expired())
		{
			throw std::runtime_error("Spawn position is occupied");
		}
	}

	void UnitManager::checkIdAvailable(UnitId id) const
	{
		if (!findById(id).expired())
		{
			throw std::runtime_error("Duplicate unit ID: " + std::to_string(id));
		}
	}

	std::weak_ptr<Unit> UnitManager::findById(UnitId id) const
	{
		auto unit = std::ranges::find(_units, id, &Unit::getId);
		if (unit == _units.end())
		{
			return {};
		}
		return *unit;
	}

	std::weak_ptr<const Unit> UnitManager::occupantAt(Position position) const
	{
		// Temporary iterate every unit. Maybe move to Map class and create a separate collection there for every cell
		auto unit = std::ranges::find(_units, position, &Unit::getPosition);
		if (unit == _units.end())
		{
			return {};
		}
		return *unit;
	}

}
