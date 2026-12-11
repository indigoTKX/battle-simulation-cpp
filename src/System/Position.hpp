#pragma once

#include <cstdint>

namespace sw
{
	struct Position
	{
		std::uint32_t x{};
		std::uint32_t y{};

		bool operator==(const Position&) const = default;
	};
}
