#include "Game.hpp"

#include <Units/ActionComponent/MoveAction.hpp>

#include <IO/Commands/CreateMap.hpp>
#include <IO/Commands/March.hpp>
#include <IO/Commands/SpawnHunter.hpp>
#include <IO/Commands/SpawnSwordsman.hpp>
#include <IO/Events/MapCreated.hpp>
#include <IO/Events/UnitSpawned.hpp>
#include <IO/System/CommandParser.hpp>

#include <stdexcept>
#include <string>

namespace sw
{
	void Game::run(std::istream& scenario)
	{
		_unitManager->clear();
		_map.reset();
		_simulationTick = 1;

		io::CommandParser parser;
		parser.add<io::CreateMap>([this](const auto& command) { createMap(command); })
			.add<io::SpawnSwordsman>([this](const auto& command) { spawnSwordsman(command); })
			.add<io::SpawnHunter>([this](const auto& command) { spawnHunter(command); })
			.add<io::March>([this](const auto& command) { march(command); });

		parser.parse(scenario);
		// check, that map exists
		tryGetMap();

		++_simulationTick;
		while (_unitManager->getUnits().size() > 1)
		{
			bool anyUnitActed = false;
			for (auto& unit : _unitManager->getUnits())
			{
				if (unit->TryAct(_simulationTick))
				{
					anyUnitActed = true;
				}
			}
			if (!anyUnitActed)
			{
				break;
			}
			++_simulationTick;
		}
	}

	const Map& Game::tryGetMap() const
	{
		if (!_map)
		{
			throw std::runtime_error("Scenario must begin with CREATE_MAP");
		}
		return *_map;
	}

	void Game::checkSpawnPosition(Position position) const
	{
		if (!tryGetMap().contains(position))
		{
			throw std::runtime_error("Spawn position is outside the map");
		}
		if (!_unitManager->occupantAt(position).expired())
		{
			throw std::runtime_error("Spawn position is occupied");
		}
	}

	void Game::createMap(const io::CreateMap& command)
	{
		if (_map)
		{
			throw std::runtime_error("Map already exists");
		}
		_map = std::make_shared<Map>(command.width, command.height);
		_eventLog->log(_simulationTick, io::MapCreated{command.width, command.height});
	}

	void Game::spawnSwordsman(const io::SpawnSwordsman& command)
	{
		const Position position{command.x, command.y};
		checkSpawnPosition(position);
		_unitManager->spawnSwordsman(
			command.unitId,
			position,
			command.hp,
			command.strength,
			_map,
			_eventLog);
		_eventLog->log(_simulationTick, io::UnitSpawned{command.unitId, "Swordsman", position.x, position.y});
	}

	void Game::spawnHunter(const io::SpawnHunter& command)
	{
		const Position position{command.x, command.y};
		checkSpawnPosition(position);
		_unitManager->spawnHunter(
			command.unitId,
			position,
			command.hp,
			command.strength,
			command.agility,
			command.range,
			_map,
			_eventLog);
		_eventLog->log(_simulationTick, io::UnitSpawned{command.unitId, "Hunter", position.x, position.y});
	}

	void Game::march(const io::March& command)
	{
		const Position target{command.targetX, command.targetY};
		if (!tryGetMap().contains(target))
		{
			throw std::runtime_error("March target is outside the map");
		}

		auto unit = _unitManager->findById(command.unitId).lock();
		if (!unit)
		{
			throw std::runtime_error("Unknown unit ID: " + std::to_string(command.unitId));
		}

		auto* movement = unit->findAction<MoveAction>();
		if (!movement)
		{
			throw std::runtime_error("Unit cannot move: " + std::to_string(command.unitId));
		}

		movement->setTarget(target, _simulationTick);
	}
}
