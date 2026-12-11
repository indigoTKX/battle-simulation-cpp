#pragma once

#include "Position.hpp"

namespace sw
{
	class Map
	{
	private:
		std::uint32_t _width;
		std::uint32_t _height;

	public:
		Map(std::uint32_t width, std::uint32_t height);
		bool contains(Position position) const;
	};
}
