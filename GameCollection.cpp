#include "GameCollection.h"
#include "Game.h"
#include <iostream>

void GameCollection::printGames() const 
{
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

void GameCollection::addGame(std::string name, std::string releaseDate, std::string genre, double rating) 
{
	// Create a Game object directly inside the gameList vector
	gameList.emplace_back(name, releaseDate, genre, rating);
}

bool GameCollection::updateGame(std::string name, GameField field, std::string newValue)
{
	int index = findGameIndex(name);
	// If the game can't be found, return false
	if (index == -1) {
		return false;
	}

	// Check field compatibility
	// Since this function is overloaded, the field must be checked against the newValue type.
	// This is only the case for `rating` as all other fields expect a string
	switch (field) {
		case GameField::rating:
			return false;

		case GameField::name:
			gameList[index].updateName(newValue);
			return true;

		case GameField::releaseDate:
			gameList[index].updateReleaseDate(newValue);
			return true;

		case GameField::genre:
			gameList[index].updateGenre(newValue);
			return true;

		default:
			return false;
	}
}

bool GameCollection::updateGame(std::string name, GameField field, double newValue) 
{
	int index = findGameIndex(name);
	// If the game can't be found, return false
	if (index == -1) {
		return false;
	}

	// Check field compatibility
	// Since the function is overloaded, this one should only accept the rating field
	if (field == GameField::rating) {
		gameList[index].updateRating(newValue);
		return true;
	}
	
	return false;
}

// Return the index of a game, searched via name. If the game can't be found, return -1.
int GameCollection::findGameIndex(std::string name) const 
{
	for (size_t i = 0; i < gameList.size(); i++) {
		if (gameList[i].getName() == name) {
			return i;
		}
	}
	return -1;
}


