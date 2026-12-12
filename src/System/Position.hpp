#pragma once

#include <algorithm>
#include <cstdint>

namespace sw
{
	struct Position
	{
		std::uint32_t x{};
		std::uint32_t y{};

		bool operator==(const Position&) const = default;
	};

	constexpr std::uint32_t getDistance(Position a, Position b)
	{
		const auto dx = a.x > b.x ? a.x - b.x : b.x - a.x;
		const auto dy = a.y > b.y ? a.y - b.y : b.y - a.y;
		return std::max(dx, dy);
	}
}
