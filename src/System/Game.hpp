#pragma once

#include "Map.hpp"
#include "UnitManager.hpp"

#include <IO/System/EventLog.hpp>

#include <cstdint>
#include <iosfwd>
#include <memory>

namespace sw::io
{
	struct CreateMap;
	struct March;
	struct SpawnHunter;
	struct SpawnSwordsman;
}

namespace sw
{
	class Game
	{
	private:
		std::shared_ptr<Map> _map;
		std::shared_ptr<UnitManager> _unitManager = std::make_shared<UnitManager>();
		std::shared_ptr<EventLog> _eventLog = std::make_shared<EventLog>();
		std::uint64_t _simulationTick{};

		const Map& tryGetMap() const;
		void checkSpawnPosition(Position position) const;

		void createMap(const io::CreateMap& command);
		void spawnSwordsman(const io::SpawnSwordsman& command);
		void spawnHunter(const io::SpawnHunter& command);
		void march(const io::March& command);

	public:
		Game() = default;
		Game(const Game&) = delete;
		Game& operator=(const Game&) = delete;

		void run(std::istream& scenario);
	};
}
