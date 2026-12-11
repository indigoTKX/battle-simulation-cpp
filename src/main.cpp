#include "System/Game.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

int main(int argc, char** argv)
{
	if (argc != 2)
	{
		throw std::runtime_error("Error: No file specified in command line argument");
	}

	std::ifstream file(argv[1]);
	if (!file)
	{
		throw std::runtime_error("Error: File not found - " + std::string(argv[1]));
	}

	sw::Game game;
	game.run(file);
}
