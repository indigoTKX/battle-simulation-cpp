#include "Map.hpp"

#include <stdexcept>

namespace sw
{
	Map::Map(std::uint32_t width, std::uint32_t height) :
			_width(width),
			_height(height)
	{
		if (width == 0 || height == 0)
		{
			throw std::invalid_argument("Map dimensions must be positive");
		}
	}

	bool Map::contains(Position position) const
	{
		return position.x < _width && position.y < _height;
	}
}
