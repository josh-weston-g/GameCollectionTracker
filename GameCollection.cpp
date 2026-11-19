#include "GameCollection.h"
#include "Game.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

bool GameCollection::loadCollection(std::string filepath)
{
	// Check that the game collection CSV file exists
	// If it does NOT exist, we return true and printGames() will inform us that the collection is empty
	if (!std::filesystem::exists(filepath)) {
		return true;
	}

	// File pointer
	std::fstream gameFile;

	// Open existing csv file for reading
	gameFile.open(filepath, std::ios::in);

	// If the file failed open return false 
	if (!gameFile.is_open()) {
		return false;
	}

	// Read each row and construct a Game object from the row data
	std::string line;
	while (std::getline(gameFile, line)) { // Read one line from the CSV
		std::string name, releaseDate, genre, ratingStr;

		// Populate all 4 game fields
		// Read the line until we encounter a comma, which separates fields
		std::stringstream s(line);
		std::getline(s, name, ',');         // name
		std::getline(s, releaseDate, ',');  // releaseDate
		std::getline(s, genre, ',');        // genre
		std::getline(s, ratingStr, ',');    // rating

		// Turn rating back in to a double
		double rating = std::stod(ratingStr);

		// Create new game object
		addGame(name, releaseDate, genre, rating);
	}

	// Close the file
	gameFile.close();
	return true;
}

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

void GameCollection::searchGame(std::string name)
{
	bool found = false;
	for (size_t i = 0; i < gameList.size(); i++) {
		// If the game is found, print the game and its details
		if (gameList[i].getName() == name) {
			found = true;
			std::cout << "\n=====================================\n";
			std::cout
				<< "Name: " << gameList[i].getName() << std::endl
				<< "Release Date: " << gameList[i].getReleaseDate() << std::endl
				<< "Genre: " << gameList[i].getGenre() << std::endl;

			// Check if the game has been rated before printing the rating
			if (gameList[i].getRating() == -1) {
				std::cout << "Rating: Not yet rated\n";
			}
			else {
				std::cout << "Rating: " << gameList[i].getRating() << std::endl;
			}
			std::cout << "=====================================\n";
		}
	}
	
	// Let the user know if no games were found matching the search input
	if (!found) {
		std::cout << "\n=================================================\n";
		std::cout << "No games were found matching your search input\n";
		std::cout << "=================================================\n";
	}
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

// Returns true if the game to remove is found, returns false if it is not found
bool GameCollection::removeGame(std::string name)
{
	int index = findGameIndex(name);
	if (index == -1) {
		return false;
	}

	gameList.erase(gameList.begin() + index);
	return true;
}

// Save the current game collection to the CSV file. Returns true if the operation succeeds, false if not
// We re-write the entire CSV file every time we save. It is built from the current GameCollection gameList in memory
bool GameCollection::saveCollection(std::string filepath)
{
	// File pointer
	std::fstream gameFile;

	// Open the CSV file if it exists, or creates a new one if not
	gameFile.open(filepath, std::ios::out | std::ios::trunc);

	// Return false if the file failed to open
	if (!gameFile.is_open()) {
		return false;
	}

	// Insert the game data into the file
	for (size_t i = 0; i < gameList.size(); i++) {
		const Game& currentGame = gameList[i];

		gameFile << currentGame.getName() << "," << currentGame.getReleaseDate() << "," << currentGame.getGenre() << "," << currentGame.getRating() << "\n";
	}

	gameFile.close();
	return true;
}

// Public method to check if a game exists inside the collection. Returns true if it does and false if it doesn't
bool GameCollection::containsGame(std::string& name) const
{
	if (findGameIndex(name) == -1) {
		return false;
	}

	return true;
}

// Return the index of a game, searched via name. If the game can't be found, return -1.
int GameCollection::findGameIndex(std::string name) const 
{
	for (size_t i = 0; i < gameList.size(); i++) {
		if (gameList[i].getName() == name) {
			return static_cast<int>(i);
		}
	}
	return -1;
}