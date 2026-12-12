#include "UnitManager.hpp"

#include "Map.hpp"

#include <Units/ActionComponent/MeleeAttack.hpp>
#include <Units/ActionComponent/MoveAction.hpp>
#include <Units/ActionComponent/PendingRemoval.hpp>
#include <Units/ActionComponent/RangedAttack.hpp>
#include <Units/Components/Health.hpp>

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
		unit->addAction<MoveAction>();
		unit->addAction<MeleeAttack>(strength);
		if (hp == 0)
		{
			unit->addAction<PendingRemoval>();
		}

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
		unit->addAction<MoveAction>();
		// Actions run in reverse order. A successful melee attack on a neighbor consumes the turn and thus forbids shooting
		unit->addAction<RangedAttack>(agility, range);
		unit->addAction<MeleeAttack>(strength);
		if (hp == 0)
		{
			unit->addAction<PendingRemoval>();
		}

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

	std::vector<std::shared_ptr<Unit>> UnitManager::getUnitsInRange(
		Position center, std::uint32_t minRange, std::uint32_t maxRange) const
	{
		std::vector<std::shared_ptr<Unit>> resultUnits;
		for (const auto& unit : _units)
		{
			const auto distance = getDistance(center, unit->getPosition());
			if (minRange <= distance && distance <= maxRange)
			{
				resultUnits.push_back(unit);
			}
		}
		return resultUnits;
	}

	void UnitManager::removeDeadUnits()
	{
		std::erase_if(_units, [](const std::shared_ptr<Unit>& unit)
		{
			return unit->findAction<PendingRemoval>() != nullptr;
		});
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
