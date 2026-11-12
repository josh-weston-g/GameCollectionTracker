#include "GameCollection.h"
#include "Game.h"
#include <iostream>

void GameCollection::printGames() {
	std::cout << "=====================================\n";
	if (gameList.size() == 0) {
		std::cout << "Game collection is currently empty.\n";
		std::cout << "=====================================\n";
		return;
	}

	for (size_t i = 0; i < gameList.size(); i++) {
		std::cout << gameList[i].getName() << std::endl;
	}
	std::cout << "=====================================\n";
}

void GameCollection::addGame(std::string name, std::string releaseDate, std::string genre, double rating) {
	// Create a Game object directly inside the gameList vector
	gameList.emplace_back(name, releaseDate, genre, rating);
}


